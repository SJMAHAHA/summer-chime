#!/usr/bin/env bash
# The master under film/ is never overwritten.
set -euo pipefail
cd "$(dirname "$0")/.."
sound=${1:-score/SummerChime.wav}
if [[ ! -f "$sound" ]]; then
    echo "Missing WAV file: $sound" >&2
    exit 1
fi
for ((frame=0; frame<300; ++frame)); do
    printf -v image 'build/frames/r%04d.ppm' "$frame"
    if [[ ! -s "$image" ]]; then
        echo "Missing frame: $image. Run ./scripts/render.sh to render all frames." >&2
        exit 1
    fi
done
filter='format=gbrp16le,zscale=matrixin=gbr:matrix=709:primariesin=709:primaries=709:transferin=709:transfer=709:rangein=full:range=limited:chromal=left:filter=spline36:dither=ordered,format=yuv420p,setsar=1'
ffmpeg -nostdin -y -hide_banner -v warning -stats -xerror -filter_threads 3 \
    -f image2 -framerate 60 -start_number 0 -i build/frames/r%04d.ppm -i "$sound" \
    -t 5.000 -map 0:v:0 -map 1:a:0 -map_metadata -1 -map_chapters -1 -vf "$filter" \
    -c:v libx264 -threads:v 4 -preset slow -profile:v high -level:v 4.2 -pix_fmt yuv420p \
    -crf 12 -maxrate 48M -bufsize 60M -g 120 -bf 3 -refs 4 \
    -x264-params "aq-mode=3:aq-strength=0.84:deblock=-1,-1:chroma-qp-offset=-2:rc-lookahead=56" \
    -colorspace bt709 -color_trc bt709 -color_primaries bt709 -color_range tv \
    -chroma_sample_location left -r 60 -fps_mode:v cfr \
    -c:a aac -b:a 320k -ar 48000 -ac 2 -movflags +faststart+write_colr \
    -video_track_timescale 60000 -metadata title="听见晴天" -metadata:s:a:0 language=und \
    build/SummerChime.mp4
echo "Saved build/SummerChime.mp4"
