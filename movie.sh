set -eo pipefail
mkdir -p out
./run record 2>record.log | ffmpeg -y -v error -f rawvideo -pix_fmt bgra -s 960x540 -r 30 -i pipe: -vf 'fade=t=out:st=98.2:d=1.18,format=yuv420p' -c:v libx264 -crf 17 -preset veryfast -threads 2 -movflags +faststart gameplay.mp4
ffmpeg -v error -y -i gameplay.mp4 -f s16le -ar 24000 -ac 1 -i movie.pcm -filter:a 'afade=t=in:d=0.34,afade=t=out:st=98.2:d=1.18' -c:v copy -c:a aac -b:a 96k -movflags +faststart out/First-Look.mp4
tail -3 record.log
