// Audio is interleaved 24 kHz signed stereo PCM. Windows pages it from a
// read-only mapping. No paths, code or decoder settings come from the trailer.
enum { ZONE_CUES=40, TITLE_CUE=40, TALE_CUE, DUEL_CUE, GUARDIAN_CUE, CUES=GUARDIAN_CUE+6,
       PLAYLIST_ID=SOUNDS+CUES, MAX_QUEUE=128, SAMPLE_RATE=24000 };
#define FOOTER_BYTES (4*CUES+8)
#define MAX_TRACK_BYTES (SAMPLE_RATE*4*600)
typedef struct {
 Clip tracks[MAX_QUEUE];
 int count, index, pos, overlap;
} MusicQueue;
static MusicQueue playlist;
static int readScore(const byte *data,size_t size){
 if(!data||size<FOOTER_BYTES||size>1024u*1024*1024||(size&3))return 0;
 // V1 holds just the scene lengths. V2 adds queue lengths followed by
 // the number of songs and the overlap in frames. Validate before committing.
 U entries=0,overlap=0;
 size_t start=size-FOOTER_BYTES;
 if(!memcmp(data+size-8,"BELLPCM2",8)){
  if(start<8)return 0;
  memcpy(&entries,data+size-16,4);memcpy(&overlap,data+size-12,4);
  if(!entries||entries>MAX_QUEUE||overlap<SAMPLE_RATE||overlap>8*SAMPLE_RATE)return 0;
  if(start<8+entries*4)return 0;
  start-=8+entries*4;
 }else if(memcmp(data+size-8,"BELLPCM1",8))return 0;
 U lengths[CUES+MAX_QUEUE];
 memcpy(lengths,data+start,4*(CUES+entries));
 for(U i=0;i<CUES+entries;i++){
  U n=lengths[i];
  if((n&3)||n>MAX_TRACK_BYTES||n>start||(i>=CUES&&n<16))return 0;
  start-=n;
 }
 if(!start)return 0;
 playlist=(MusicQueue){.count=(int)entries,.overlap=(int)overlap};
 for(U i=0;i<CUES+entries;i++){
  U n=lengths[i];
  Clip c={(short*)(data+start),(int)n/4,2};
  if(i<CUES)clips[SOUNDS+i]=c;
  else playlist.tracks[i-CUES]=c;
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
// One virtual music voice owns the queue. The playhead survives changes
// of room, including interruptions by specific tracks and the chapel organ.
static void queueFrame(float *left,float *right){
 MusicQueue *q=&playlist;
 int next=q->index+1==q->count?0:q->index+1;
 Clip a=q->tracks[q->index],b=q->tracks[next];
 int overlap=(int)lo(q->overlap,lo(a.n,b.n)/4);
 int pos=q->pos++,intro=pos-(a.n-overlap);
 float l=a.p[2*pos],r=a.p[2*pos+1];
 if(intro>=0){
  // Equal power at the join, including the wrap to the first track.
  float angle=(PI*.5f)*(intro+.5f)/overlap;
  float outgoing=cosf(angle),incoming=sinf(angle);
  l=l*outgoing+b.p[2*intro]*incoming;
  r=r*outgoing+b.p[2*intro+1]*incoming;
 }
 if(q->pos>=a.n){q->index=next;q->pos=overlap;}
 *left=l;*right=r;
}
static void scoreLoop(int cue,int stock,float gain){
 int custom=SOUNDS+cue;
 loop(0,clips[custom].n?custom:playlist.count?PLAYLIST_ID:stock,gain);
}
// Fade between the playlist and a dedicated scene in the audio callback.
// Interpolate squared levels so incoming and outgoing energy sum smoothly.
static float scoreGain(Voice *s){
 if(s->goal!=s->target){
  s->from=s->v;s->goal=s->target;
  s->span=s->remaining=(!s->goal||!s->from)?18000:6000;
 }
 if(s->remaining>0){
  float remaining=(float)--s->remaining/s->span;
  s->v=s->remaining?sqrtf(sq(s->from)*smooth(remaining)+sq(s->goal)*smooth(1-remaining)):s->goal;
 }
 return s->v*.25f*volume[0];
}
