// The studio appends interleaved 24 kHz stereo PCM, followed by 49 little-endian
// byte counts and an 8-byte signature. No paths, plugins, scripts or decoders.
// The read-only mapping lives as long as the process. Windows faults in only
// the pages used by the current music voice and its outgoing crossfade.
enum { ZONE_CUES=40, TITLE_CUE=40, TALE_CUE, DUEL_CUE, GUARDIAN_CUE, CUES=GUARDIAN_CUE+6 };
#define FOOTER_BYTES (4*CUES+8)
#define MAX_TRACK_BYTES (24000*4*600)
static int readScore(const byte *data,size_t size){
 if(!data||size<FOOTER_BYTES||size>1024u*1024*1024||(size&3)||memcmp(data+size-8,"BELLPCM1",8))return 0;
 size_t start=size-FOOTER_BYTES;
 U lengths[CUES];
 memcpy(lengths,data+start,sizeof lengths);
 each(i,lengths){
  U n=lengths[i];
  if((n&3)||n>MAX_TRACK_BYTES||n>start)return 0;
  start-=n;
 }
 if(!start)return 0;
 each(i,lengths){
  U n=lengths[i];
  if(n)clips[SOUNDS+i]=(Clip){(short*)(data+start),(int)n/4,2};
  start+=n;
 }
 return 1;
}
#ifdef _WIN32
static void loadScore(void){
 static WCHAR path[32768];
 DWORD n=GetModuleFileNameW(NULL,path,countof(path));
 if(!n||n>=countof(path))return;
 HANDLE file=CreateFileW(path,GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_DELETE,NULL,OPEN_EXISTING,0,NULL);
 if(file==INVALID_HANDLE_VALUE)return;
 LARGE_INTEGER size;
 HANDLE map=NULL;
 if(GetFileSizeEx(file,&size)&&size.QuadPart>=FOOTER_BYTES&&size.QuadPart<=1024LL*1024*1024)
  map=CreateFileMappingW(file,NULL,PAGE_READONLY,0,0,NULL);
 CloseHandle(file);
 if(!map)return;
 const byte *data=MapViewOfFile(map,FILE_MAP_READ,0,0,0);
 CloseHandle(map);
 if(data&&!readScore(data,(size_t)size.QuadPart))UnmapViewOfFile(data);
}
#endif
static void scoreLoop(int cue,int stock,float gain){
 int custom=SOUNDS+cue;
 loop(0,clips[custom].n?custom:stock,gain);
}
