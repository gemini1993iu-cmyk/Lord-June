// Speech is rendered on top of a live view of the world, with independent speakers.
static void bubbleRound(int x,int y,int w,int h,int rad,U c,int a){
 for(int j=0;j<h;j++){
 int d=hi(0,rad-lo(j,h-j-1)),off=rad-sqrtf(rad*rad-d*d);
 box(x+off,y+j,w-2*off,1,c,a);}
}
// Camera positions are independent of the walking sprites. The middle ground
// uses an eye-level portrait. The near edge is the other side of the exchange.
static int speechTop=648;
static int actorFace(int id){
 return human(id)?likeness[obj[id].who]:0;
}
static int merchantFace(){
 return likeness[FIRST_SHOP+storeId];
}
#include "performance.h"
static void subtitle(int f,int x,int y,const char*s,U c){
 for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++)if(i||j)text(f,x+i,y+j,s,0x0b0705);
 text(f,x,y,s,c);
}
// Wrap before placing the choice list. The pointer uses precisely these rows.
static int spoken(int f,int x,int y,int maxWidth,int centerAlign,const char *s,int step,U color,int draw){
 int rows=0;
 while(s&&*s){
  int j=0,last=0,width=0;char b[512];
  while(j<510&&s[j]&&s[j]!='\n'){
   int c=(unsigned char)s[j]-32;if(s[j]==' ')last=j;
   if((unsigned)c<96)width+=widths[f][c];
   if(width>maxWidth&&j){if(last)j=last;break;}j++;
  }
  memcpy(b,s,j);b[j]=0;
  if(draw)subtitle(f,x-(centerAlign?len(f,b)/2:0),y+rows*step,b,color);
  s+=j;if(*s==' '||*s=='\n')s++;rows++;
 }
 return rows;
}
static void conversation(int face,const char *name,const char *line,const char **opts,int n,const char *heading){
 composeShot(face,face&&(dialog<READ_RELIC||dialog==WARD_TALK)&&!atCounter()&&!(dialog>=37&&dialog<=46)&&!strcmp(name,"June"));
 int f=23,step=31,w=945;
 int rows=spoken(f,0,0,w,1,line,step,0,0);
 int base=594-(rows-1)*step,top=base-36;
 int total=0,sizes[5];
 for(int i=0;i<n;i++){sizes[i]=12+28*spoken(23,0,0,455,0,opts[i],28,0,0);total+=sizes[i];}
 int first=hi(48,lo(467,top-35)-total),x=675;
 speechTop=n?first:top;
 if(heading)spoken(20,576,44,846,1,heading,24,0xffdc94,1);
 if(n){
  for(int xx=518;xx<W;xx++){
   int a=181*smooth((xx-518)/167.f);
   box(xx,first,1,total,0x0a0705,a);
   for(int j=0;j<36;j++){
    int k=a*smooth(1-j/36.f);
    dot(xx,first-j-1,mix(pix[(first-j-1)*W+xx],0x0a0705,k));
    dot(xx,first+total+j,mix(pix[(first+total+j)*W+xx],0x0a0705,k));
   }
  }
 }
 for(int i=0,y=first;i<n;i++){
  answerArea(x-52,y,W-x+40,sizes[i]);
  if(choice==i){
   int u=x-24,v=y+19;
   for(int j=-8;j<=8;j++){
    int end=9-abs(j)*2;
    rect(u-9,v+j,end+10,1,0xfdda81);
    if(abs(j)<6)rect(u-7,v+j,end+2,1,0x32210f);
   }
  }
  spoken(23,x,y+19,455,0,opts[i],28,i==choice?0xffd56d:0xfffbee,1);
  y+=sizes[i];
 }
 subtitle(20,576-len(20,name)/2,top+1,name,0xffd797);
 spoken(f,576,base,w,1,line,step,0xfffdf4,1);
 if(!n)subtitle(20,1008,625,"E   Continue",0xe3c79b);
}
static void speech(){
 Speech s=lines(dialog);
 if(dialog==93){
  defocus();box(0,0,W,H,0x080b18,177);
  actor(actorFace(16),269,44,575,0,1.07);
  plate(vellum,784,231,642);
  center(10,784,131,"By order of Veyran",0x742817);
  center(9,784,221,"Admit the bearer to the lower court.",0x381c10);
  center(9,784,264,"June, tracker of Aster",0x381c10);
  plate(lots[373],506,329,152);
  testimony("Perrin",s.s,"E    Continue");return;
 }
 if(dialog==91||dialog==92){
  twoJunes(1,0);testimony("Perrin    /    The south quay",s.s,"E    Continue");return;
 }
 if(dialog==READ_PROOF&&g.jobs<15&&warrants[g.jobs].proof){proof();return;}
 int cast=human(s.who)?s.who:human(speaker)?speaker:0;
 // A location or object is a caption, never an NPC and never June.
 const char *who=s.who==0?"June":cast>=CHAMBERLAIN?obj[cast].label:
   cast?names[cast]:(unsigned)s.who<countof(names)?names[s.who]:"June";
 if(dialog==818||dialog==819){
  composeShot(actorFace(18),dialog==819);
  title(21,576,401,dialog==818?"Sister Linnet":"June",GOLD);
  title(23,576,449,dialog==818?s.s:"Play the prayer with the arrow keys or WASD.",CREAM);
  for(int i=0;i<4;i++){
   int x=408+i*112;
   diamond(x,501,melody>i?10:6,melody>i?MINT:GOLD);
   title(23,x,540,((char*[]){"D","F#","A","E"})[i],CREAM);
   title(20,x,575,((char*[]){"Up","Left","Right","Down"})[i],SILVER);
  }
  return;
 }
 char rank[152];const char *tag=NULL;
 if(dialog>=OFFER_WORK&&dialog!=FREE_TALK){
  if(dialog==CHECK_SEAL||dialog==AT_PORTCULLIS)strcpy(rank,"Castle watch");
  else if(dialog==OFFER_WORK&&!g.jobs)strcpy(rank,"The chamberlain's warrant");
  else if(dialog==NEXT_WORK&&clearance(g.jobs))strcpy(rank,clearance(g.jobs));
  else if(g.jobs>=15)strcpy(rank,"Royal audience");
  else if(dialog==REPORT_WORK)sprintf(rank,"%s        +%d copper",warrants[g.jobs].title,3+g.jobs/5+(g.judgements>>g.jobs&1));
  else strcpy(rank,warrants[g.jobs].title);
  tag=rank;
 }
 const char *options[]={s.a,s.b,s.c};
 conversation(actorFace(cast),who,s.s,options,s.a?2+!!s.c:0,tag);
}

static void feedConversation(){
 char b[3][84];const char *o[]={b[0],b[1],b[2],"Leave"};
 for(int i=0;i<3;i++)snprintf(b[i],sizeof b[i],"%s   -   1 copper   (own %d)",item(APPLE+i).name,g.feed[i]);
 const char *uses[]={"For horses, cattle, sheep and pigs","For cats and hounds","For hens and wild birds",""};
 conversation(likeness[FIRST_VENDOR+feedStand],stands[feedStand].name,answer,o,4,uses[choice]);
 wallet(46,51,78,24);
}
