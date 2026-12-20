gcc -O3 shots.c codec.o -lm -o shots && ./shots && cat shot*.raw|ffmpeg -loglevel error -y -f rawvideo -pix_fmt bgra -s 960x540 -i pipe: -vf format=rgb24 -start_number 0 shot%02d.png
