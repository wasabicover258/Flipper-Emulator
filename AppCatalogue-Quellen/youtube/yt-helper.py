#!/usr/bin/env python3
# Helper of the YouTube app (Flipper Emulator): runs yt-dlp for the app.
# Reads one JSON request per line on stdin and answers with JSON lines on stdout:
#   {"op":"search","tag":T,"q":Q,"n":N}  -> {"ev":"results","tag":T,"items":[...]} and,
#                                           per picture, {"ev":"thumb","id":ID,"path":P}
#   {"op":"get","id":ID,"out":PATH}      -> {"ev":"progress",...}, {"ev":"finished",...}
#   {"op":"cancel"}                      -> stops the running download
# Errors come as {"ev":"error","tag":T,"msg":M}. SPDX-License-Identifier: MIT
import copy, json, os, sys, threading, time, urllib.request, concurrent.futures

HERE = os.path.dirname(os.path.abspath(__file__))
LIB = os.environ.get('YT_LIB') or os.path.join(HERE, '..', '..', 'lib', 'youtube', 'python')
QJS = os.environ.get('YT_QJS') or os.path.join(HERE, '..', '..', 'bin', 'qjs')
CACHE = os.environ.get('YT_CACHE') or os.path.join(os.path.expanduser('~'), '.cache', 'flipper-youtube')
sys.path.insert(0, os.path.abspath(LIB))
os.makedirs(os.path.join(CACHE, 'thumbs'), exist_ok=True)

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

try:
    t0 = time.time()
    import yt_dlp
    from yt_dlp.utils import DownloadError
    log(f'yt-dlp {yt_dlp.version.__version__} loaded in {time.time() - t0:.1f} s')
except Exception as e:  # noqa
    send(ev='fatal', msg=f'yt-dlp could not start: {e}')
    sys.exit(1)

send(ev='hello', version=yt_dlp.version.__version__)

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
# With JavaScript (QuickJS) there is format 18: picture and sound in one file.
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

def download_part(vid, info, fmt, out, part, errors):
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
                    progress_hooks=[hook], overwrites=True, fixup='never', js_runtimes={})
        with yt_dlp.YoutubeDL(opts) as ydl:
            ydl.process_ie_result(copy.deepcopy(info), download=True)
        send(ev='finished', id=vid, part=part)
    except Exception as e:  # noqa
        errors.append(e)
        log(f'{vid} {part}: {short(e)}')
        cancel.set()

def get_split(vid, vout, aout):
    """Fast way: no JavaScript, picture and sound downloaded side by side."""
    opts = dict(BASE, js_runtimes={})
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
    ts = [threading.Thread(target=download_part, args=(vid, info, VIDEO_FMT, vout, 'v', errors), daemon=True),
          threading.Thread(target=download_part, args=(vid, info, AUDIO_FMT, aout, 'a', errors), daemon=True)]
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

def do_get(req):
    vid, vout, aout = req['id'], req['out'], req['aout']
    with dl_lock:
        cancel.clear()
        do_get.user_cancel = False
        ways = [('split', lambda: get_split(vid, vout, aout))]
        if os.path.exists(QJS):
            ways.append(('muxed', lambda: get_muxed(vid, vout)))
        if os.environ.get('YT_ONLY'):
            ways = [w for w in ways if w[0] == os.environ['YT_ONLY']]
        err = None
        for n, (name, fn) in enumerate(ways):
            if do_get.user_cancel:
                break
            send(ev='stage', id=vid, msg='Asking YouTube' if n == 0 else 'Asking YouTube another way (up to 1 min)')
            clear(vout, aout)
            try:
                fn()
                send(ev='done', id=vid)
                return
            except Exception as e:  # noqa
                err = e
                log(f'{name}: {short(e)}')
                if not do_get.user_cancel:
                    cancel.clear()
        if do_get.user_cancel:
            send(ev='error', tag='get', id=vid, msg='cancelled')
        else:
            send(ev='error', tag='get', id=vid, msg=short(err) if err else 'no way to load this video')

do_get.user_cancel = False

def main():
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
        elif op == 'quit':
            break
    os._exit(0)

main()
