// Speech is rendered on top of a live view of the world, with independent speakers.
static void bubbleRound(int x,int y,int w,int h,int rad,U c,int a){
 for(int j=0;j<h;j++){
 int d=hi(0,rad-lo(j,h-j-1)),off=rad-sqrtf(rad*rad-d*d);
 box(x+off,y+j,w-2*off,1,c,a);}
}
static void bubble(int x,int y,int w,int h,int right){
 int dir=right?1:-1,u=x+(right?w:0),v=y+lo(37,h*.5);
 bubbleRound(x-1,y+4,w+3,h+2,20,0x120d17,118);
 for(int i=0;i<3;i++){
 int b=i*2;
 U c=i==0?0x191219:i==1?0xb7a080:0x4a4339;
 bubbleRound(x+b,y+b,w-2*b,h-2*b,20-b,c,256);
 for(int j=-5;j<23-b*2;j++){
 int d=(23-b*2-j)*.44f;rect(u+dir*j,v-d-j*.32f,2,d*2+1,c);}
 }
 box(x+20,y+5,w-40,2,0x81735b,110);
}
static void outlined(int f,int x,int y,const char*s,int width,int pitch,U c){
 for(int i=0;i<8;i++)wrap(f,x+(int[]){-2,2,0,0,-2,2,-2,2}[i],y+(int[]){0,0,2,-2,-2,-2,2,2}[i],s,width,pitch,0x181214,1);
 wrap(f,x,y,s,width,pitch,c,1);
}
static const char *answerLine(int n){
 switch(n){
 case 91:return "Then take my boots.";
 case 92:return "I know the way, Perrin.";
 case 16:return "I am awake, I swear.";
 case KING:return g.mission?"I go, my liege.":"Aye. Every summer.";
 case 101:return "Three nights in a row?";
 case 103:return "I shall be worthy of it.";
 case 104:return "I shall hear her out.";
 case 105:return "She has my word too.";
 case 106:return "My thanks.";
 case 107:return "By the well. Aye.";
 case GUARD:return g.guard==2?"Until my return.":g.mission?"A highwayman?":"Aye, Sir Alden.";
 case 201:case 205:return "Two strokes. Ready?";
 case 202:return "Watch his shoulders.";
 case 203:return "I shall try words first.";
 case WATCH:return "On foot? Good heavens.";
 case TOLL:return "Ten whole paces?";
 case 702:return g.bell?"What lay in the cart?":"And did they stop?";
 case 703:return "An empty cart that lows?";
 case 705:return "Fare thee well.";
 case 706:return "See that thou dost.";
 case CHIEF:return g.mission==3?"At first light.":g.news?"Aye, good chief.":"Breathe, Kirodu.";
 case 601:return "Did the watch see aught?";
 case 602:return "What scares a wolf?";
 case 604:return "Thy mother called?";
 case 605:return "Where did it lead?";
 case 606:return "Show me the way.";
 case 607:return "Where on the hill?";
 case 608:return "Good. Now, the trail.";
 case 609:return "I shall return.";
 case 610:return "Lorkarada...";
 case 401:return "Tell me, Mara.";
 case 402:return "From beneath the earth?";
 case 404:return "I shall look there.";
 case FARMER:return "No broken lock?";
 case 17:return g.page==2?"Beneath the well?":"I see.";
 case 820:return "The last note lingers.";
 case 19:return "I shall find him.";
 case 20:return "Well struck, Hobb.";
 case 21:return g.pin?"Will it hold?":"I know the way.";
 case 22:return "I hear thee, Captain.";
 case 823:return "Beneath thy feet?";
 case 824:return "Hugh. Aye.";
 case 825:return "Keep it well, Hugh.";
 case 826:return "Save it for the road.";
 case 827:return "We still know his deed.";
 case 828:return "My thanks, steward.";
 case 26:return "Even the horses?";
 default:return NULL;
 }}
static int speechTop=648;
static void speech(){
 Speech s=lines(dialog);int npc=human(speaker),right=s.who==0||!npc;
 int n=s.a?2+!!s.c:0;
 const char*reply=n||right?NULL:answerLine(dialog);
 fog(248,400,0x0a151d,186,0);
 if(dialog==90){fog(0,129,0x251424,202,1);title(2,576,35,"Chapter I",GOLD);title(3,576,76,"The Missing Herd",CREAM);}
 if(npc)closeup(speaker,0,!right);
 closeup(0,1,right);
 if(dialog==818||dialog==819){
 bubble(314,392,524,212,right);
 center(2,576,428,dialog==818?"Sister Linnet":"Lord June",GOLD);
 center(8,576,470,dialog==818?"Listen to the four notes":"Answer with the arrow keys or WASD",CREAM);
 for(int i=0;i<4;i++){
 int xx=408+i*112;int active=melody>i;
 diamond(xx,508,active?10:6,active?MINT:GOLD);
 center(8,xx,542,((char*[]){"D","F#","A","E"})[i],CREAM);
 center(7,xx,573,((char*[]){"Up","Left","Right","Down"})[i],SILVER);}
 return;}
 int f=8,pitch=29,w=clamp(len(f,s.s)+51,165,reply?430:486);
 int rows=wrap(f,0,0,s.s,w-44,0,0,0);
 if(rows>4){f=7;pitch=25;rows=wrap(f,0,0,s.s,w-44,0,0,0);}
 int h=29+pitch*rows;
 const char*ans[]={s.a,s.b,s.c};
 int w2=148,h2=0;
 if(n){
  for(int i=0;i<n;i++)w2=hi(w2,lo(506,len(7,ans[i])+67));
  h2=24;for(int i=0;i<n;i++)h2+=10+25*wrap(7,0,0,ans[i],w2-62,0,0,0);
 }else if(reply){w2=clamp(len(8,reply)+52,148,282);h2=30+29*wrap(8,0,0,reply,w2-44,0,0,0);}
 int x=right?835-w:317;
 int y=611-h-(h2?h2+10:0);if(y<speechTop)speechTop=y;
 bubble(x,y,w,h,right);
 outlined(f,x+22,y+16+pitch/2,s.s,w-44,pitch,0xfffdf3);
 if(h2){
 int y2=611-h2,x2=834-w2;
 bubble(x2,y2,w2,h2,1);
 if(reply)outlined(8,x2+22,y2+31,reply,w2-44,29,0xfffcf4);
 else{
 int v=y2+12;
 for(int i=0;i<n;i++){
  int hh=10+25*wrap(7,0,0,ans[i],w2-62,0,0,0);
  if(choice==i){bubbleRound(x2+10,v,w2-20,hh,9,0x86633c,255);diamond(x2+26,v+hh/2,6,0xffdc83);}
  outlined(7,x2+41,v+18,ans[i],w2-62,25,choice==i?0xffefae:0xf5f1e7);
  v+=hh;}
 }}
 if(npc){int nx=331,ny=y-17;int nw=len(7,names[speaker])+28;
 bubbleRound(nx-7,ny-16,nw,31,10,0x211b1b,225);
 text(7,nx+7,ny,names[speaker],0xffda8e);}
 else if(s.who>0&&s.who<16)title(7,574,y-21,names[s.who],GOLD);
 const char*prompt=n?"Arrows to choose    Enter to answer":"E   Continue";
 title(7,576,632,prompt,0xffedbf);
 if(!n)diamond(576+len(7,prompt)/2+14,631+2*sin(now*5),4,GOLD);
}
