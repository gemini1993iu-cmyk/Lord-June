// Animal cues use the effects mixer. Each nearby animal has its own stride,
// reaction and breathing clocks. A single voice per call prevents retriggering.
enum {APPROACH, GREET, CHEW, DISTANT};
static float animalRange(int i){
 float range=dist(g.x,g.y,herd[i].x,life[i][2]);
 return smooth((300-range)/238);
}
static void animalCue(int i,int clip,float gain,float speed){
 float level=animalRange(i)*gain;
 if(level<.003f)return;
 float pan=clamp((herd[i].x-g.x)/300.f,-.63f,.63f);
 Voice *v=soundAt(clip,level,pan?pan:.001f);
 v->speed=speed;
}
static void animalCall(int i,int event){
 Animal *a=herd+i;
 int horse=i==0||i==3,bird=pens[i].food==GRAIN;
 float pitch=.95f+.09f*rng(i*13+(int)(a->beat*7));
 if(event==CHEW){
  int food=bird?116:i==11?117:i==5||i==4?115:114;
  animalCue(i,food,bird?.24f:.34f,pitch*(i==5?1.24f:i==9?.81f:horse?.86f:1));
  if(i==5)animalCue(i,120,.27f,.98f);
  if(horse)animalCue(i,118,.13f,i?.94f:1.08f);
  if(i==4)animalCue(i,119,.12f,1);
 }else{
  int id=100+i;
  if(event==APPROACH){
   // A soft acknowledgment on opening the panel leaves room for Greet.
   id=horse?118:i==4?119:i==5?125:-1;
   if(id<0||now<a->hello)return;
   a->hello=now+4;
  }else if(event==DISTANT){
   id=horse?118:i==4?119:i==5?120:id;
  }
  for(int j=5;j<countof(voices);j++)if(voices[j].id==id&&voices[j].v)return;
  animalCue(i,id,event==DISTANT?.092f:event==APPROACH?.148f:i==5?.42f:bird?.235f:.315f,pitch);
 }
 a->call=10+8*rng(i*31+(int)a->beat);
}
static void animalStep(int i,float distance){
 Animal *a=herd+i;
 int horse=i==0||i==3,small=pens[i].food==GRAIN;
 a->stride-=distance;
 if(a->stride>0)return;
 unsigned n=a->contact++;
 a->stride+=horse?(n%2?8:6):i==4?9:small?9:i==5?7:5;
 int footfall=horse?(i?123:121)+n%2:i>=8&&!small?121+n%2:
              (small?87:i==5?83:91)+n%4;
 float pitch=(horse?1:i>=8&&!small?1.22f:small?1.75f:1.43f)*(.946f+.105f*rng(n+41*i));
 animalCue(i,footfall,horse?.235f:i>=8&&!small?.115f:small?.072f:.125f,pitch);
}
