#!/bin/sh
# Minimal LGPL FFmpeg (decoders only) for the Video Test app. Usage: build-ffmpeg.sh <src> <out> <aarch64|native>
set -eu
SRC=$1; OUT=$2; ARCH=$3
B=$OUT.build; rm -rf "$B"; mkdir -p "$B" "$OUT"
cd "$B"
COMMON="--prefix=$OUT --enable-static --disable-shared --disable-programs --disable-doc --disable-network --disable-autodetect
 --disable-everything --disable-avdevice --disable-avfilter --enable-pic
 --enable-avcodec --enable-avformat --enable-swscale --enable-swresample
 --enable-protocol=file
 --enable-demuxer=mov,matroska,mp3,avi,mpegts,ogg,flv
 --enable-decoder=h264,hevc,mpeg4,mpeg2video,mpeg1video,vp8,vp9,av1,mjpeg,aac,aac_latm,mp3,mp3float,mp2,opus,vorbis,flac,ac3,pcm_s16le,pcm_s24le,pcm_f32le
 --enable-parser=h264,hevc,mpeg4video,mpegvideo,vp8,vp9,av1,aac,aac_latm,mpegaudio,opus,vorbis,flac,ac3
 --enable-bsf=h264_mp4toannexb,hevc_mp4toannexb,aac_adtstoasc,vp9_superframe_split"
if [ "$ARCH" = aarch64 ]; then
  "$SRC/configure" $COMMON --enable-cross-compile --arch=aarch64 --target-os=linux --cross-prefix=aarch64-linux-gnu- --cc=aarch64-linux-gnu-gcc --extra-cflags="-O2" >/dev/null
else
  "$SRC/configure" $COMMON --extra-cflags="-O2" >/dev/null
fi
make -j"$(nproc)" >/dev/null 2>&1 || make
make install >/dev/null
