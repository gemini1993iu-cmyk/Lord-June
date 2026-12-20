gcc -O3 peek.c codec.o -lm -o peek && ./peek |ffmpeg -v error -y -f rawvideo -pix_fmt bgra -s 960x540 -i pipe: -vf scale=720:405,format=rgb24 peek%d.png
