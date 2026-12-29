// Intercut witnesses with what they saw. All shots use June's existing portrait,
// in the same costume, once in firelight and once in the light off the river.
static void riverside(Img image){
 int h=image.w*H/W,w=image.w;
 if(h>image.h){h=image.h;w=h*W/H;}
 sprite(image,0,0,W,H,(image.w-w)/2,(image.h-h)/2,w,h,0,0);
 box(0,0,W,H,0x030d20,126);
}
static void doubleExposure(int x,int y,float scale,float angle,float visible,int reflection){
 Img a=faces[0];
 float co=cosf(angle)/scale,si=sinf(angle)/scale;
 for(int v=0;v<H;v++)for(int u=0;u<W;u++){
  // Reflect the second figure about its lip. At the quay the body is lying down.
  float sx=201-(u-x)*co-(v-y)*si,sy=120+(v-y)*co-(u-x)*si;
  if(sx<0||sy<0||sx>=a.w-1||sy>=a.h-1)continue;
  U *s=a.p+(int)sx+a.w*(int)sy;
  int k=(sx-(int)sx)*256,l=(sy-(int)sy)*256;
  U c=mix(mix(s[0],s[1],k),mix(s[a.w],s[a.w+1],k),l);
  int alpha=((((s[0]>>24)*(256-k)+(s[1]>>24)*k)*(256-l)+((s[a.w]>>24)*(256-k)+(s[a.w+1]>>24)*k)*l)>>16);
  if(!alpha)continue;
  if(angle)alpha*=smooth((u-466)/216.f);
  if(reflection)alpha*=1-smooth((sq((u-x)/132.f)+sq((v-y)/138.f)-.63f)/.37f);
  c=inks(c,0,0,sx,sy);
  int grey=((c>>16&255)+2*(c>>8&255)+(c&255))/4;
  U light=mix(tint(c,.52,.86,1.2),rgb(grey*.75,grey*1.02,grey*1.12),126);
  float rim=.86f+.08f*sinf(.067f*v+now*2)+.05f*sinf(.14f*v-now*3);
  U *p=pix+v*W+u;
  *p=mix(*p,tint(light,rim,rim,rim),alpha*visible);
 }
}
static void testimony(const char *name,const char *line,const char *action){
 fog(298,227,0x030812,249,0);box(0,525,W,123,0x030812,249);
 int rows=spoken(23,0,0,938,1,line,30,0,0);
 int top=577-(rows-1)*30;
 title(21,576,top-36,name,GOLD);rule(576,top-16,116);
 spoken(23,576,top,938,1,line,30,CREAM,1);
 title(20,576,621,action,MINT);
}
static void twoJunes(int quay,int gate){
 float q=gate?smooth((parting-.16f)/.56f):1;
 if(quay)riverside(mere);
 else if(!gate)defocus();
 box(0,0,W,H,0x050818,gate?115*q:69);
 glow(283,248,332,0xff8738,64*q);glow(869,241,320,0x1f8bbe,87*q);
 if(quay)firelight(588,212,247);
 actor(0,quay?304:278,quay?-23:8,quay?657:581,0,1.04f);
 if(quay)doubleExposure(827,272,2.47,1.33,1,0);
 else doubleExposure(853+89*(1-q),221,2.55f,0,q,0);
 for(int k=0;k<47;k++){
  float t=fmodf(now*(.17f+.24f*rng(17*k))+rng(k+722),1);
  int x=606+491*rng(k+14),y=30+427*t;
  box(x,y,1,5+rng(k+2)*22,0x8dd4fc,70*q*sinf(t*PI));
 }
 fog(0,95,0x050812,180,1);
}
static void gateAnswer(){
 if(g.finished==2){
  twoJunes(0,1);
  testimony("Morada",g.word?
   (g.word==1?"June bites his tongue. The other mouth keeps moving. 'The shade,' it tells him. Hugh's watchword. Outside, a fist strikes the gate twice. Then it waits.":
    "June bites his tongue. The other mouth keeps moving. 'The ferryman,' it tells him. Hugh's watchword. Outside, a fist strikes the gate twice. Then it waits."):
   "June bites his tongue. The other mouth keeps moving. 'Pip,' it says. Outside, a fist strikes the village gate twice. Then it waits.",
   parting>.8?"E    Return to title":"");
 }else{
  glow(315,222,286,0xff9146,36);
  actor(0,307,57,537,0,.85f);
  if(g.moth)token(0,410,383+4*sinf(now*3),48);
  testimony("Morada",g.soulLaw==3?
   "Two knocks. June waits until daylight for the third. At the ford Mara has left him a cup of tea. This time he drinks it while it is hot.":
   "Two knocks. June waits until daylight for the third. It never comes. He puts his forehead to the oak. 'I was six,' he says. 'I couldn't hold on.'",
   parting>.8?"E    Return to title":"");
 }
}

// The same huntsman appears in Ansel's testimony and at the ford.
// Fade only the apparition. The far bank remains visible through the figure.
static void apparition(int x,int y,int d,int reverse,float opacity){
 Img a=shades[FATHER];int w=a.w*d/hi(a.w,a.h),h=a.h*d/hi(a.w,a.h);
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  int u=x+i-w/2,v=y+j-h/2;
  if((unsigned)u>=W||(unsigned)v>=H)continue;
  U c=a.p[(reverse?w-i-1:i)*a.w/w+(j*a.h/h)*a.w];
  if(!(c>>24))continue;
  int k=(c>>24)*opacity*(1-smooth((v-325)/120.f));
  U *dst=pix+v*W+u;
  *dst=mix(*dst,reverse?tint(c,.44,.82,1.18):c,k);
 }
}
static void riverMemory(int i){
 riverside(i==32?mere:ford);
 if(i==32){
  actor(0,241,32,537,0,1.09);
  glow(767,201,342,0x468fbd,104);
  token(32,775,252,437);
  doubleExposure(775,264,1.29,0,.94,1);
  glow(851,203,75,0x72d2ff,93);
 }else{
  glow(309,219,294,0xf8994b,65);glow(822,220,328,0x3889b6,99);
  apparition(293,242,536,0,1);apparition(860,245,536,1,.91);
  if(i==16)plate(lots[373],576,291,165);
  else{plate(lots[373],567,264,179);token(0,617,303+6*sinf(3*now),72);}
 }
 testimony(traces[i].title,memoryText(i),"E    Continue        Esc    Close");
}
static void fordVision(){
 riverside(ford);
 float release=g.soulLaw==1?0:smooth((now-visionStart-.7f)/4.7f);
 int x=816+99*release,d=442-163*release;
 glow(x,231,222,0x91cceb,98-62*release);
 apparition(x,246-42*release,d,1,1-release);
 firelight(564,362,264);
 actor(0,244,28,536,0,1.07);
 testimony("The last lamp",memoryText(47),"E    Continue        Esc    Close");
}
static void proof(){
 int j=g.jobs;
 defocus();box(0,0,W,H,0x040714,177);
 ribbon(83,86,986,473,233);
 title(21,576,133,"THE CHAMBERLAIN'S WARRANT",GOLD);
 title(3,576,189,warrants[j].title,MILK);rule(576,229,324);
 glow(289,360,176,0xe79540,42);
 switch(j){
  case 1:plate(findings[BOOTS],270,357,173);plate(exhibit[15],337,422,108);break;
  case 2:plate(findings[BIER],250,358,236);plate(findings[MALLET],356,390,186);break;
  case 4:
   plate(vellum,284,355,339);
   for(int i=0;i<5;i++)rect(169,332+i*8,230,1,0x74422a);
   for(int i=0;i<4;i++){
    int x=189+i*40,y=364-(int[]){0,8,16,4}[i];oval(x,y,6,4,INK,255);rect(x+4,y-19,2,20,INK);
   }
   oval(361,345,9,13,0x64351e,186);center(9,281,401,"Home",0x491912);break;
  case 6:plate(findings[PAPER],246,344,275);plate(coins[2],341,399,96);break;
  case 7:plate(exhibit[4],241,355,200);plate(findings[BRASS_KEY],357,393,183);break;
  case 8:plate(exhibit[16],268,351,196);break;
  case 10:plate(findings[BLACK_BOOK],246,357,161);firelight(362,380,176);break;
  case 12:plate(exhibit[5],257,342,208);plate(findings[COPPERS],357,393,112);break;
 }
 wrap(23,459,300,warrants[j].clue,504,31,CREAM,1);
 title(20,576,510,"E    Continue        Esc    Close",MINT);
}
