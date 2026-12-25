#!/usr/bin/env python3
# Helper of the YouTube app (Flipper Emulator): runs yt-dlp for the app.
# Reads one JSON request per line on stdin and answers with JSON lines on stdout:
#   {"op":"search","tag":T,"q":Q,"n":N}  -> {"ev":"results","tag":T,"items":[...]} and,
#                                           per picture, {"ev":"thumb","id":ID,"path":P}
#   {"op":"get","id":ID,"out":PATH}      -> {"ev":"progress",...}, {"ev":"finished",...}
#   {"op":"cancel"}                      -> stops the running download
# Errors come as {"ev":"error","tag":T,"msg":M}. SPDX-License-Identifier: MIT
#
# 1.1: YouTube changes how it hands out videos every few weeks, and only a newer yt-dlp
# knows the new way. The helper therefore keeps yt-dlp up to date by itself: once a day
# it looks whether yt-dlp's nightly builds (github.com/yt-dlp/yt-dlp-nightly-builds) have
# a newer version, downloads it and checks it against the build's SHA2-256SUMS. It is
# used from the next start of the app on, and right away for a video that failed with the
# old one (in a fresh helper process, the "worker").
import copy, hashlib, json, os, re, subprocess, sys, threading, time, urllib.error, urllib.request, concurrent.futures

HERE = os.path.dirname(os.path.abspath(__file__))
LIB = os.environ.get('YT_LIB') or os.path.join(HERE, '..', '..', 'lib', 'youtube', 'python')
QJS = os.environ.get('YT_QJS') or os.path.join(HERE, '..', '..', 'bin', 'qjs')
CACHE = os.environ.get('YT_CACHE') or os.path.join(os.path.expanduser('~'), '.cache', 'flipper-youtube')
UPD = os.path.join(CACHE, 'yt-dlp-update')
NIGHTLY = 'https://github.com/yt-dlp/yt-dlp-nightly-builds/releases'
WORKER = '--worker' in sys.argv
os.makedirs(os.path.join(CACHE, 'thumbs'), exist_ok=True)

def vkey(v):
    return tuple(int(x) for x in re.findall(r'\d+', v or '')[:4]) or (0,)

def bundled_version():
    try:
        with open(os.path.join(LIB, 'yt_dlp', 'version.py'), encoding='utf-8') as f:
            m = re.search(r"__version__\s*=\s*'([^']+)'", f.read())
        return m.group(1) if m else ''
    except OSError:
        return ''

def updated():
    """The newest checked download of yt-dlp: (version, path) or ('', '')."""
    best = ('', '')
    try:
        names = os.listdir(UPD)
    except OSError:
        return best
    for n in names:
        z = os.path.join(UPD, n, 'yt-dlp.zip')
        if re.match(r'^\d{4}\.\d{2}\.\d{2}(\.\d+)?$', n) and os.path.isfile(z) and os.path.isfile(z + '.ok'):
            if vkey(n) > vkey(best[0]):
                best = (n, z)
    return best

# the newer of the two: the yt-dlp inside the app or the one downloaded later
_uv, _uz = updated()
USING = 'update' if (_uz and vkey(_uv) > vkey(bundled_version())) else 'bundled'
if os.environ.get('YT_FORCE_BUNDLED'):
    USING = 'bundled'
sys.path.insert(0, os.path.abspath(LIB))
if USING == 'update':
    sys.path.insert(0, _uz)

out_lock = threading.Lock()
def send(**ev):
    with out_lock:
        sys.stdout.write(json.dumps(ev) + '\n')
        sys.stdout.flush()

def log(msg):
    sys.stderr.write(time.strftime('%H:%M:%S ') + str(msg) + '\n')
    sys.stderr.flush()

class Quiet:
    def debug(self, m): pass
    def info(self, m): pass
    def warning(self, m): log('warning: ' + m)
    def error(self, m): log('error: ' + m)

def load_ytdlp():
    t0 = time.time()
    import yt_dlp
    from yt_dlp.utils import DownloadError
    log(f'yt-dlp {yt_dlp.version.__version__} loaded in {time.time() - t0:.1f} s')
    return yt_dlp, DownloadError

try:
    yt_dlp, DownloadError = load_ytdlp()
except Exception as e:  # noqa
    if USING != 'update':
        send(ev='fatal', msg=f'yt-dlp could not start: {e}')
        sys.exit(1)
    # the downloaded yt-dlp does not start here (for example it needs a newer Python):
    # never use it again, back to the one inside the app
    log(f'downloaded yt-dlp {_uv} does not start ({e}), using the one of the app')
    try:
        os.replace(_uz + '.ok', _uz + '.bad')
    except OSError:
        pass
    sys.path.remove(_uz)
    for m in [m for m in sys.modules if m == 'yt_dlp' or m.startswith('yt_dlp.') or m.startswith('yt_dlp_ejs')]:
        del sys.modules[m]
    USING = 'bundled'
    try:
        yt_dlp, DownloadError = load_ytdlp()
    except Exception as e2:  # noqa
        send(ev='fatal', msg=f'yt-dlp could not start: {e2}')
        sys.exit(1)

if not WORKER:
    send(ev='hello', version=yt_dlp.version.__version__)
log(f'yt-dlp {yt_dlp.version.__version__} ({USING})')

# IPv4 only: the emulator's network (QEMU user networking under WSL) has no IPv6 route,
# and YouTube's video servers answer on IPv6 first ("Network is unreachable").
BASE = {'quiet': True, 'no_warnings': False, 'logger': Quiet(), 'socket_timeout': 20, 'retries': 3,
        'noplaylist': True, 'cachedir': os.path.join(CACHE, 'yt-dlp'), 'source_address': '0.0.0.0'}

thumb_pool = concurrent.futures.ThreadPoolExecutor(max_workers=4)

def fetch_thumb(vid):
    path = os.path.join(CACHE, 'thumbs', vid + '.jpg')
    if not os.path.exists(path):
        for name in ('mqdefault.jpg', 'default.jpg'):
            try:
                req = urllib.request.Request(f'https://i.ytimg.com/vi/{vid}/{name}', headers={'User-Agent': 'Mozilla/5.0'})
                with urllib.request.urlopen(req, timeout=15) as r:
                    data = r.read()
                with open(path + '.tmp', 'wb') as f:
                    f.write(data)
                os.replace(path + '.tmp', path)
                break
            except Exception as e:  # noqa
                log(f'thumb {vid}: {e}')
    if os.path.exists(path):
        send(ev='thumb', id=vid, path=path)

def do_search(req):
    tag, q, n = req.get('tag', ''), req.get('q', ''), int(req.get('n', 12))
    try:
        opts = dict(BASE, extract_flat='in_playlist', skip_download=True)
        with yt_dlp.YoutubeDL(opts) as ydl:
            info = ydl.extract_info(f'ytsearch{n}:{q}', download=False)
        items = []
        for e in info.get('entries') or []:
            if not e or not e.get('id') or len(e['id']) != 11:
                continue
            if e.get('live_status') in ('is_live', 'is_upcoming'):
                continue
            items.append({'id': e['id'], 'title': e.get('title') or '', 'channel': e.get('channel') or e.get('uploader') or '',
                          'dur': int(e.get('duration') or 0), 'views': int(e.get('view_count') or 0)})
        send(ev='results', tag=tag, items=items)
        for it in items:
            thumb_pool.submit(fetch_thumb, it['id'])
    except Exception as e:  # noqa
        log(f'search {q!r}: {short(e)}')
        send(ev='error', tag=tag, msg=short(e))

NET_WORDS = ('Unable to download', 'urlopen error', 'name resolution', 'timed out', 'Connection refused',
             'Network is unreachable', 'Unable to connect', 'Connection reset', 'Remote end closed')

def short(e):
    m = str(e).replace('\n', ' ').replace('\r', ' ').strip()
    for p in ('ERROR: ', '[youtube] '):
        m = m.replace(p, '')
    if any(w in m for w in NET_WORDS):
        return 'No connection to YouTube. Is the Flipper online? (' + m[:120] + ')'
    return m[:300]

# Without JavaScript YouTube gives picture and sound as two files (DASH). Small H.264
# pictures first: the panel is 256x144 and the emulated Flipper decodes them fastest.
VIDEO_FMT = ('bv[height<=144][vcodec^=avc1]/bv[height<=240][vcodec^=avc1]/bv[height<=360][vcodec^=avc1]/'
             'bv[height<=240]/bv*[height<=360]/wv')
AUDIO_FMT = 'ba[acodec^=mp4a][abr<=70]/ba[acodec^=mp4a]/ba/wa'
# With JavaScript (QuickJS) there is format 18: picture and sound in one file (YouTube is
# phasing it out, December 2026), and the two-file formats of the web clients.
MUXED_FMT = ('18/b[height<=360][vcodec^=avc1][acodec!=none]/b[height<=360][vcodec!=none][acodec!=none]/'
             'b[vcodec!=none][acodec!=none]')

cancel = threading.Event()
dl_lock = threading.Lock()

def clear(*paths):
    for out in paths:
        for p in (out, out + '.part', out + '.ytdl'):
            try:
                os.remove(p)
            except OSError:
                pass

def download_part(vid, info, fmt, out, part, errors, js=False):
    last = [0.0]
    def hook(d):
        if cancel.is_set():
            raise DownloadError('cancelled')
        now = time.time()
        if d.get('status') == 'downloading' and now - last[0] > 0.4:
            last[0] = now
            send(ev='progress', id=vid, part=part, done=int(d.get('downloaded_bytes') or 0),
                 total=int(d.get('total_bytes') or d.get('total_bytes_estimate') or 0), speed=int(d.get('speed') or 0))
    try:
        opts = dict(BASE, format=fmt, outtmpl={'default': out}, nopart=True, noprogress=True,
                    progress_hooks=[hook], overwrites=True, fixup='never', **(js_opts() if js else {'js_runtimes': {}}))
        with yt_dlp.YoutubeDL(opts) as ydl:
            ydl.process_ie_result(copy.deepcopy(info), download=True)
        send(ev='finished', id=vid, part=part)
    except Exception as e:  # noqa
        errors.append(e)
        log(f'{vid} {part}: {short(e)}')
        cancel.set()

def js_opts():
    return {'js_runtimes': {'quickjs': {'path': QJS}}} if os.path.exists(QJS) else {'js_runtimes': {}}

def get_split(vid, vout, aout, js=False):
    """Picture and sound downloaded side by side. Without JavaScript it is fast; with it
    (QuickJS solves YouTube's challenge) slower, but it works for nearly every video."""
    opts = dict(BASE, **(js_opts() if js else {'js_runtimes': {}}))
    with yt_dlp.YoutubeDL(opts) as ydl:
        info = ydl.extract_info(f'https://www.youtube.com/watch?v={vid}', download=False, process=False)
    chosen = {}
    for part, fmt in (('v', VIDEO_FMT), ('a', AUDIO_FMT)):
        with yt_dlp.YoutubeDL(dict(opts, format=fmt)) as ydl:
            r = ydl.process_ie_result(copy.deepcopy(info), download=False)
        if not r.get('format_id') or (part == 'v' and r.get('vcodec') in (None, 'none')) or (part == 'a' and r.get('acodec') in (None, 'none')):
            raise DownloadError(f'no {"picture" if part == "v" else "sound"} format')
        chosen[part] = r
    v, a = chosen['v'], chosen['a']
    send(ev='info', id=vid, mode='split', title=info.get('title') or '', dur=int(info.get('duration') or 0),
         format=f"{v.get('format_id')} {v.get('width')}x{v.get('height')} {v.get('vcodec')} + {a.get('format_id')} {a.get('acodec')}",
         vsize=int(v.get('filesize') or v.get('filesize_approx') or 0), asize=int(a.get('filesize') or a.get('filesize_approx') or 0))
    log(f"{vid}: split {v.get('format_id')} + {a.get('format_id')}")
    errors = []
    ts = [threading.Thread(target=download_part, args=(vid, info, VIDEO_FMT, vout, 'v', errors, js), daemon=True),
          threading.Thread(target=download_part, args=(vid, info, AUDIO_FMT, aout, 'a', errors, js), daemon=True)]
    for t in ts:
        t.start()
    for t in ts:
        t.join()
    if errors:
        raise errors[0]

def get_muxed(vid, out):
    """Slow way: QuickJS solves YouTube's JavaScript, one file with picture and sound."""
    last = [0.0]
    def hook(d):
        if cancel.is_set():
            raise DownloadError('cancelled')
        now = time.time()
        if d.get('status') == 'downloading' and now - last[0] > 0.4:
            last[0] = now
            send(ev='progress', id=vid, part='v', done=int(d.get('downloaded_bytes') or 0),
                 total=int(d.get('total_bytes') or d.get('total_bytes_estimate') or 0), speed=int(d.get('speed') or 0))
    opts = dict(BASE, format=MUXED_FMT, outtmpl={'default': out}, nopart=True, noprogress=True,
                progress_hooks=[hook], overwrites=True, fixup='never', js_runtimes={'quickjs': {'path': QJS}})
    with yt_dlp.YoutubeDL(opts) as ydl:
        info = ydl.extract_info(f'https://www.youtube.com/watch?v={vid}', download=False)
        if cancel.is_set():
            raise DownloadError('cancelled')
        send(ev='info', id=vid, mode='muxed', title=info.get('title') or '', dur=int(info.get('duration') or 0),
             format=info.get('format') or '', vsize=int(info.get('filesize') or info.get('filesize_approx') or 0), asize=0)
        log(f'{vid}: muxed {info.get("format")}')
        ydl.process_ie_result(info, download=True)
    send(ev='finished', id=vid, part='v')

def try_ways(vid, vout, aout):
    """The ways one after the other; True when one worked, else the last error."""
    ways = [('split', lambda: get_split(vid, vout, aout))]
    if os.path.exists(QJS):
        ways.append(('split-js', lambda: get_split(vid, vout, aout, js=True)))
        ways.append(('muxed', lambda: get_muxed(vid, vout)))
    if os.environ.get('YT_ONLY'):
        ways = [w for w in ways if w[0] == os.environ['YT_ONLY']]
    err = None
    for n, (name, fn) in enumerate(ways):
        if do_get.user_cancel:
            break
        send(ev='stage', id=vid, msg='Asking YouTube' if n == 0 else 'Asking YouTube another way (up to 2 min)')
        clear(vout, aout)
        try:
            fn()
            return True
        except Exception as e:  # noqa
            err = e
            log(f'{name}: {short(e)}')
            if not do_get.user_cancel:
                cancel.clear()
    return err

def http_get(url, limit, timeout=30):
    req = urllib.request.Request(url, headers={'User-Agent': 'FlipperEmulator-YouTube/1.1'})
    with urllib.request.urlopen(req, timeout=timeout) as r:
        data = r.read(limit + 1)
    if len(data) > limit:
        raise ValueError('download too large')
    return data

class NoRedirect(urllib.request.HTTPRedirectHandler):
    def redirect_request(self, *a, **k):
        return None

def newest_nightly():
    """The tag of the newest nightly build, from where github.com sends .../latest."""
    opener = urllib.request.build_opener(NoRedirect)
    req = urllib.request.Request(NIGHTLY + '/latest', headers={'User-Agent': 'FlipperEmulator-YouTube/1.1'})
    try:
        opener.open(req, timeout=20)
    except urllib.error.HTTPError as e:
        loc = e.headers.get('Location', '')
        m = re.search(r'/releases/tag/(\d{4}\.\d{2}\.\d{2}(?:\.\d+)?)$', loc)
        if m:
            return m.group(1)
    return ''

upd_lock = threading.Lock()

def fetch_update(force=False):
    """Download a newer yt-dlp if there is one: (version, path) of the newest one we have."""
    with upd_lock:
        stamp = os.path.join(UPD, 'checked')
        try:
            if not force and time.time() - os.path.getmtime(stamp) < 12 * 3600:
                return updated()
        except OSError:
            pass
        os.makedirs(UPD, exist_ok=True)
        try:
            tag = newest_nightly()
            have = max(vkey(bundled_version()), vkey(updated()[0]))
            if tag and vkey(tag) > have and not os.path.exists(os.path.join(UPD, tag, 'yt-dlp.zip.bad')):
                base = f'{NIGHTLY}/download/{tag}/'
                sums = http_get(base + 'SHA2-256SUMS', 64 * 1024).decode('utf-8', 'replace')
                m = re.search(r'^([0-9a-f]{64})\s+\*?yt-dlp$', sums, re.M)
                if not m:
                    raise ValueError('no checksum for yt-dlp in SHA2-256SUMS')
                data = http_get(base + 'yt-dlp', 40 * 1024 * 1024, timeout=120)
                if hashlib.sha256(data).hexdigest() != m.group(1):
                    raise ValueError('the download does not match its SHA-256')
                d = os.path.join(UPD, tag)
                os.makedirs(d, exist_ok=True)
                z = os.path.join(d, 'yt-dlp.zip')
                with open(z + '.tmp', 'wb') as f:
                    f.write(data)
                os.replace(z + '.tmp', z)
                with open(z + '.ok', 'w') as f:
                    f.write(m.group(1) + '\n')
                log(f'yt-dlp {tag} downloaded and checked')
                # keep the newest two
                for old in sorted((n for n in os.listdir(UPD) if re.match(r'^\d{4}\.', n)), key=vkey)[:-2]:
                    for f in ('yt-dlp.zip', 'yt-dlp.zip.ok'):
                        try:
                            os.remove(os.path.join(UPD, old, f))
                        except OSError:
                            pass
                    try:
                        os.rmdir(os.path.join(UPD, old))
                    except OSError:
                        pass
            if tag:
                with open(stamp, 'w') as f:
                    f.write(tag + '\n')
        except Exception as e:  # noqa
            log(f'yt-dlp update: {short(e)}')
        return updated()

worker = {'p': None}

def run_worker(req, vid):
    """The same request in a fresh helper process, with the newest yt-dlp."""
    env = dict(os.environ)
    env.pop('YT_FORCE_BUNDLED', None)
    p = subprocess.Popen([sys.executable, os.path.abspath(__file__), '--worker'], stdin=subprocess.PIPE,
                         stdout=subprocess.PIPE, stderr=sys.stderr, env=env, universal_newlines=True)
    worker['p'] = p
    p.stdin.write(json.dumps(req) + '\n')
    p.stdin.close()
    ok = False
    for line in p.stdout:
        try:
            ev = json.loads(line)
        except ValueError:
            continue
        if ev.get('ev') == 'done':
            ok = True
            continue
        if ev.get('ev') in ('error', 'hello'):
            continue
        send(**ev)
    p.wait()
    worker['p'] = None
    return ok

def do_get(req):
    vid, vout, aout = req['id'], req['out'], req['aout']
    with dl_lock:
        cancel.clear()
        do_get.user_cancel = False
        res = try_ways(vid, vout, aout)
        if res is True:
            send(ev='done', id=vid)
            return
        err = res
        if not WORKER and not do_get.user_cancel:
            # YouTube changed something? A newer yt-dlp may know it.
            send(ev='stage', id=vid, msg='Looking for a newer yt-dlp')
            v, z = fetch_update(force=True)
            if z and vkey(v) > vkey(yt_dlp.version.__version__) and not do_get.user_cancel:
                send(ev='stage', id=vid, msg=f'Trying again with yt-dlp {v}')
                if run_worker(req, vid):
                    send(ev='done', id=vid)
                    return
        if do_get.user_cancel:
            send(ev='error', tag='get', id=vid, msg='cancelled')
        else:
            send(ev='error', tag='get', id=vid, msg=short(err) if err else 'no way to load this video')

do_get.user_cancel = False

def main():
    if WORKER:
        # one request from the helper that started us, then done
        line = sys.stdin.readline()
        try:
            do_get(json.loads(line))
        except Exception as e:  # noqa
            send(ev='error', tag='get', id='', msg=short(e))
        sys.stdout.flush()
        os._exit(0)
    # the daily look for a newer yt-dlp, in the background
    threading.Thread(target=lambda: (time.sleep(20), fetch_update()), daemon=True).start()
    for line in sys.stdin:
        line = line.strip()
        if not line:
            continue
        try:
            req = json.loads(line)
        except ValueError:
            continue
        op = req.get('op')
        if op == 'search':
            threading.Thread(target=do_search, args=(req,), daemon=True).start()
        elif op == 'get':
            threading.Thread(target=do_get, args=(req,), daemon=True).start()
        elif op == 'cancel':
            do_get.user_cancel = True
            cancel.set()
            p = worker.get('p')
            if p:
                try:
                    p.kill()
                except OSError:
                    pass
        elif op == 'quit':
            break
    os._exit(0)

main()
