// The chapel's recorded D, E, F sharp and A organ pipes form a playable D major scale.
// Transpose from the nearest sample. Fractional position belongs to each voice.
static const char *pitch[]={"D","E","F#","G","A","B","C#","D'","E'","F#'","-"};
static int replay,beat,lit;
static float beatLeft,litTime;
static void chime(int i){
 static const int samples[]={42,45,43,43,44,44,44,44,44,44};
 static const int steps[]={0,0,0,1,0,2,4,5,7,9};
 if(i==10)return;
 Voice *v=soundAt(samples[i],.42f,(i-4)*.057f);
 v->speed=powf(2,steps[i]/12.f);
 lit=i;litTime=.35;
}
static void compose(){
 litTime-=dt;
 if(key[ESC]||key[PLAY]){replay=menu=0;save(1);return;}
 if(key[LEFT])g.tempo=hi(48,g.tempo-6);
 if(key[RIGHT])g.tempo=lo(180,g.tempo+6);
 if(key[ERASE]&&g.notes){replay=0;g.notes--;}
 if(key[HIT]&&g.notes){replay=!replay;beat=0;beatLeft=0;}
 for(int i=0;i<=10;i++)if(key[i==10?ACT:NOTE+i]){
  replay=0;chime(i);
  if(g.notes<32)g.score[g.notes++]=i;
 }
 if(replay){
  beatLeft-=dt;
  if(beatLeft<=0){
   if(beat>=g.notes){replay=0;return;}
   chime(g.score[beat++]);beatLeft+=60.f/g.tempo;
  }
 }
}
static void hymn(){
 box(0,0,W,H,0x090e1c,174);ribbon(97,52,958,544,245);
 center(3,576,106,"The spirit organ",GOLD);rule(576,143,269);
 char b[120];sprintf(b,"%d / 32 beats           %d bpm           Left  /  Right    Tempo",g.notes,g.tempo);
 center(1,576,176,b,CREAM);
 for(int i=0;i<32;i++){
  int x=185+i%16*52,y=i<16?239:301,active=replay?i==beat-1:i==g.notes;
  box(x-23,y-26,46,51,active?0x34716c:0x1f303b,232);
  if(i<g.notes)center(1,x,y,pitch[g.score[i]],active?GOLD:CREAM);
  else if(active)diamond(x,y,4,GOLD);
 }
 for(int i=0;i<10;i++){
  int x=198+i*84;char k[]={'0'+(i+1)%10,0};
  box(x-36,355,72,89,litTime>0&&lit==i?0x55b29a:0xe5cd9f,255);
  center(1,x,383,pitch[i],INK);center(2,x,417,k,INK);
 }
 center(0,576,484,g.notes==32?"Full score    Backspace removes the last beat    Number keys still play":"1 to 0    Add a note         E    Add a rest         Backspace    Undo",CREAM);
 center(1,576,538,replay?"Space    Stop                 Esc    Save and close":"Space    Play arrangement            Esc    Save and close",GOLD);
}
