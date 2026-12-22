set -eo pipefail
name=$1
shift
"$@" 2>$name.log | ffmpeg -v error -y -f rawvideo -pixel_format bgra -video_size 1152x648 -framerate 24 -i pipe: -vf 'format=yuv420p' -c:v libx264 -preset veryfast -threads 2 -crf 18 -maxrate ${MAX_RATE:-945k} -bufsize 1500k ${name}v.mp4
ffmpeg -v error -y -i ${name}v.mp4 -f s16le -ar 24000 -ac 2 -i $name.pcm -c:v copy -af volume=-2.0dB -c:a aac -b:a 112k -movflags +faststart $name.mp4
ls -lh $name.mp4
