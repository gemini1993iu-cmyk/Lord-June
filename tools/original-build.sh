set -e
source ./env
zig cc -target x86_64-windows-gnu -O3 -ffast-math -s main.c codec.obj data.obj june.res -lgdi32 -lwinmm -luser32 -Wl,--subsystem,windows -o LordJune.exe
file LordJune.exe
objdump -p LordJune.exe|grep "DLL Name"
