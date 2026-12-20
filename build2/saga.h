// Coordinates in metres. The ford faces the valley, the gate opens toward it.
static float sd,sp,sceneAngle;
static Img horizon[4];
static float submerge;
static void skyline(){
 for(int i=0;i<4;i++){char name[20];sprintf(name,"sky%d.jpg",i);horizon[i]=load(name);}
}
static void flare3(int x,int y,int rad,U col,float gain){
 int x0=hi(0,x-rad),x1=lo(pw-1,x+rad),y0=hi(0,y-rad),y1=lo(ph-1,y+rad);
 for(int v=y0;v<=y1;v++)for(int u=x0;u<=x1;u++){
 float w=1-(sq(x-u)+sq(y-v))/(rad*rad);if(w<=0)continue;w*=w*gain;
 int j=v*pw+u;U a=frame[j];frame[j]=rgb((a>>16&255)+w*(col>>16&255),(a>>8&255)+w*(col>>8&255),(a&255)+w*(col&255));}}
static void firelight(Vec pos,float rad,U col,float k){
 Vec h=proj(cam(pos));if(h.z<0)return;
 flare3(h.x,h.y,clamp(rad*h.z*fov,1,480),col,k);}
static U skyLo,skyHi;
static float noisea[16384];static int noiseLoaded;
static float field(float u,float v){
 int x=(int)floorf(u),y=(int)floorf(v);float a=smooth(u-x),b=smooth(v-y);
 int j=(y&127)*128,k=((y+1)&127)*128,l=x&127,m=(x+1)&127;
 return (noisea[j+l]*(1-a)+noisea[j+m]*a)*(1-b)+(noisea[k+l]*(1-a)+noisea[k+m]*a)*b;}
static void set3(float x,float y,float z,float yaw,float pitch,float d,float lens,int tone){
 sceneAngle=yaw;
 int wild=page==17,sk=page<=2?0:wild?1:page>=25&&page<=27?3:2;
 Img skyTex=horizon[sk];
 float azimuth=((float[]){.585,.82,.366,.575})[sk];
 float swell=wild?submerge:0;
 float texX[RW],cosV[RW];
 for(int i=0;i<RW;i++){
  float tx=(i-RW*.5)/lens;
  texX[i]=(azimuth+(atanf(tx)-yaw)/(PI*2))*skyTex.w;
  cosV[i]=1/sqrtf(1+tx*tx);
 }
 camera(RW,RH,vec(x,y,z),yaw,pitch,d,lens,tone);
 if(!noiseLoaded){each(i,noisea)noisea[i]=rng(i);noiseLoaded=1;}
 sd=sinf(pitch);sp=cosf(pitch);
 skyLo=((U[]){0xffdb96,0xff7e33,0xffd099,0x9cabc4})[tone];
 skyHi=((U[]){0x285371,0x31172f,0x593a61,0x1b203c})[tone];
 for(int b=0;b<RH;b++){
 float v=(b-RH*.5)/lens,dy=v*sp+sd;
 float gt=dy>.0001?(d*sd+y)/dy:1e4;
 float cloud=clamp(-dy*2.23,.015,1);
 U sky=mix(skyLo,skyHi,256*sqrtf(cloud));
 for(int a=0;a<RW;a++){
 float u=(a-RW*.5)/lens;int n=a+b*RW;
 int tx=(int)texX[a]&(skyTex.w-1),ty=clamp((.5f+dy*cosV[a]/PI)*skyTex.h,0,skyTex.h-1);
 U landscape=skyTex.p[tx+ty*skyTex.w];
 if(tone==1)landscape=tint(landscape,1.19,.55,.39);
 else if(tone==3)landscape=tint(landscape,.56,.75,1);
 if(dy>0&&gt<46){
 float X=u*gt,Z=d*sp+gt*(-sp+sd*v);
 float px=x+cosf(yaw)*X-sinf(yaw)*Z,pz=z+cosf(yaw)*Z+sinf(yaw)*X;
 float grit=field(px*1.4,pz*1.4)*.47+field(px*6,pz*6)*.23+.3*field(px*.5,pz*.5);
 int road=fabsf(px+.35f*sinf(pz))<1.59+.51*grit;
 U loC=road?0x67534b:0x214c49,hiC=road?0xdabc8a:0x82ab64;
 if(tone==1){loC=0x2e1c29;hiC=0xa55532;}
 if(tone==3){loC=0x22233a;hiC=0x647583;}
 U c=mix(loC,hiC,228*grit);
 float liquid=wild?clamp((swell*25-15-pz)+field(px,pz)*.65,0,1):
 (page==10?clamp(2.5-fabsf(pz+1.55f),0,1):0);
 if(liquid>0){
 float wave=field(px*1.9f,pz*12-now*2)*.6f+field(px+.7*now,pz*4)*.4;
 U surf=mix(0x0a3646,0x679faf,clamp(309*wave-32,0,230));
 if(wave>.71||liquid<.48)surf=mix(surf,0xd5ebd8,192);
 c=mix(c,surf,liquid*255);
 }
 frame[n]=mix(c,landscape,clamp((gt-10)*11.7,0,256));
 zbuf[n]=1/gt;
 }else{
 float xx=2*u-yaw,yy=3*dy;
 float n0=field(xx*2+now*.08,yy*2+80)*.65+field(xx*7+now*.17,yy*7)*.27+field(xx*19+now*.19,yy*16)*.08;
 frame[n]=mix(landscape,mix(sky,skyHi,clamp((n0-.34)*336,0,170)),tone==1?150:tone==3?125:55);}
 }}
 flare3(261-yaw*136,100-sd*lens,116,tone==1?0xff4014:0xffce84,.76);
}
static void shade3(float x,float z,float k,U c,int alpha){
 Vec h=proj(cam(vec(x,.072,z)));if(h.z<=0)return;
 float size=lo(180,k*fov*h.z),r=size*.43+1;
 for(int i=hi(0,h.y-r);i<lo(ph,h.y+r+1);i++)for(int j=hi(0,h.x-size);j<lo(pw,h.x+size+1);j++){
 float t=1-sq((j-h.x)/size)-sq((i-h.y)/r);
 if(t>0&&zbuf[i*pw+j]<h.z*1.13)frame[i*pw+j]=mix(frame[i*pw+j],c,t*alpha);}}
static void cast3(int id,float x,float y,float z,float k,float angle,int act,float f,int arm){
 if(y<=.1)shade3(x-.08,z,.54*k,0x191322,213);
 actor3(id,vec(x,y,z),k,angle,act,f,0,0,arm);}
static void hills(){
 // Only the near ridge is geometry. The skyline behind it keeps its world bearing.
 if(page==10||page==11||page==12){
  object3(56,-4.6,0,-4,.86,.4);
  object3(57,3.65,-.2,-6,.72,2.1);
 }
}
static void belfry(float x,float y,float z,float sc,float yaw,float rock){
 Mat root=matrix(vec(x,y,z),0,yaw,0,sc);
 renderModel(55,root,NULL,0);
 Mat bell=matrix(vec(0,2.77,0),0,0,0,1);
 renderModel(54,mul(root,mul(pivot(vec(0,3.49,0),rock,0,.4*rock),bell)),NULL,0);
}
static void town(float hurt){
 hills();
 int rebuilt=page>=25;
 if(!rebuilt)object3(35,6,-9*hurt,-24,2.05,.18);
 else object3(34,6,-4*hurt,-12,3.2,-.67);
 belfry(-3.35,-4.7*hurt,-5.31,1.22,.29,.59*sinf(now*4.45));
 object3(34,4.28,-4.4*hurt,-4.71,3.35,-.55);
 object3(33,-4.9,-2.54*hurt,-1.53,3.29,.52);
 if(page==17){
  object3(33,-.62,-3*hurt,-10,3.3,.14);
  object3(47,-7,-5*hurt,-15,3.3,.14);
  object3(36,9,-4*hurt,-8,3.42,.14);
 }else{
  object3(56,3.54,-.1,-1.15,.97,.18);
  object3(56,-2.95,-.16,1.8,1.23,.48);
 }
}
static void flagstones(){
 for(int i=-1;i<=1;i++)for(int k=-2;k<=1;k++)object3(40,4*i,-.041,4*k,1,(i+2*k)*PI*.5);}
static void gate(float f){
 hills();flagstones();
 for(int i=-1;i<=1;i+=2){
 object3(41,i*4,0,-3.45,1,0);object3(44,i*2.38,0,-3.1,1.26,0);
 object3(46,i*4.21,.3,-3.39,.92,0);}
 Mat root=matrix(vec(.08,.01,-3.13),0,0,0,1.79);
 renderModel(51,root,NULL,0);
 renderModel(52,mul(root,pivot(vec(.92,0,.02),0,f*1.55,0)),NULL,0);
 renderModel(53,mul(root,pivot(vec(-1,0,.02),0,-f*1.55,0)),NULL,0);
 firelight(vec(0,1.19,-3.5),3.8,0xff5418,.46*f);
}
static void fort(int broken){
 // The approach to the river runs between the watch tower and the old gatehouse.
 flagstones();
 object3(47,5.82,broken?-2.1:0,-12,2.73,-.33);
 if(broken){
   object3(43,-5.3,-.23,-5.92,1.04,.15);
   object3(43,4.99,-.8,-5.56,1.07,-.3);
   object3(57,-3.7,-.2,-6.37,.7,1.14);
   object3(43,-1.47,-2.95,-6.6,1.2,.37);
   for(int i=0;i<9;i++)object3(49,(i%2?-1:1)*(1.69+rng(3*i)*2),0,-4+rng(i)*2,.7+1.47*rng(2*i),i*5.51);
   renderModel(45,matrix(vec(1.36,.16,-2.54),1.49,-.41,.41,.81),NULL,0);
 }else{
   object3(42,0,0,-6.5,1,0);object3(41,-4,0,-6.5,1,0);object3(41,4,0,-6.5,1,0);
   object3(45,-3,0,-6.5,1,0);object3(45,3,0,-6.5,1,0);
 }
}
static void cinders(int fire,float amount){
 int n=fire?136:38;
 for(int i=0;i<n;i++){
 float k=rng(i+4),s=now*(fire?1.33:.38)*(.7+1.12*k);
 int u=(int)(rng(i+20)*pw+pw*3+s*17+13*sinf(s+i))%pw,v=(int)(rng(i+401)*ph+ph*3-fmodf(s*38,ph))%ph;
 if(k>.56)flare3(u,v,3+4*k,fire?0xff5b12:0xffde70,amount*.45*k);
 int j=u+pw*v;frame[j]=mix(frame[j],fire?0xffb452:0xffefaa,amount*(80+130*k));}}
static void magic(float t){
 Vec p=proj(cam(vec(.13,1.62,.2)));
 for(int i=0;i<440;i++){
 float a=now*.91+i*2.4f,dist=lo(470,p.z*fov*(.4+1.75*rng(i))*(1-t*.89));
 int x=p.x+dist*cosf(a),y=p.y+dist*sinf(a)*.62;
 if((unsigned)x<pw&&(unsigned)y<ph){
 frame[x+y*pw]=0xfff7c9;if(i%5==0)flare3(x,y,6,0x5ff9ec,.43);}}
 flare3(p.x,p.y,46+182*t,0x4af7ea,t*.45);flare3(p.x,p.y,7+21*t,0xffffcf,.51);}
static void ashes(float x,float z){
 Vec p=proj(cam(vec(x,0,z)));float k=clamp(fov*p.z,1,281);
 for(int j=0;j<84;j++){
 float a=rng(j+15),f=fmodf(a+now*(.74+rng(j)*.4),1);
 float u=p.x+k*(rng(j+10)-.5)*(.53-f*.37);
 flare3(u,p.y-f*.92*k,2+k*(.04+.044*(1-f)),j%3?0xff5a0d:0xffc629,.14*(1-f));}
 flare3(p.x,p.y-.26*k,k*.68,0xff650d,.58);}
static void aftermath(){
 for(int i=0;i<4;i++){
 float x=((float[]){-1.61,.97,-.48,2.55})[i],z=((float[]){-.96,-.3,-2.6,-1.76})[i];
 shade3(x,z,.78,0x67152a,250);
 cast3(i%2?22:7,x,0,z,1,i*1.3,FALLEN,0,0);}
 renderModel(30,matrix(vec(-.64,.14,.47),1.49,.57,.52,.74),NULL,0);
 renderModel(31,matrix(vec(.2,.2,-.32),1.4,.22,0,.66),NULL,0);}
static void grade(){
 for(int y=0;y<ph;y++)for(int x=0;x<pw;x++){
 float r=sq((x-pw*.5f)/(pw*.62f))+sq((y-ph*.46)/(ph*.77));
 float w=1-.45*r*r;int n=x+y*pw;
 U c=frame[n];frame[n]=tint(c,w,lo(1.0,w+.015),lo(1.05,w+.111));}
 composite(0,0,3,1,101);
}
static void splash(float t,float x,float y){
 if(t<0||t>1.27)return;
 for(int i=0;i<145;i++){
 float u=x+(rng(i+611)-.65)*198*t,v=y-rng(i+933)*105*t+172*t*t;
 if(u>=0&&u<pw-1&&v>=0&&v<ph-2){int j=(int)u+(int)v*pw;frame[j]=i%2?0x8c102a:0xb01428;frame[j+pw]=frame[j];}}}
static void cinematic(){
 float t=lo(1,age/cuts[page].t),s=smooth(t),n=now*6.7;
 int fire=0;
 switch(page){
 case 0:{
 float u=sinf(age*.22);
 set3(-.02,1.34,0,-.31+.06*u,.04,3.3+.18*u,237,0);town(0);
 cast3(0,1.46,0,.26,1.09,-1.22,STILL,0,0);
 break;}
 case 1:set3(0,2.64,-4,.19-.38*t,.17,11-4*t,235,0);town(0);
 cast3(8,-.44,0,2-2*t,1,3.1,PACE,n,0);
 cast3(19,.16,0,1.55-2*t,.96,3.1,PACE,n,0);break;
 case 2:set3(-.23,1.42,0,-.49+.32*t,.025,2.1-.6*t,294,0);town(0);cast3(4,-.32,0,0,1,.41,STILL,0,0);break;
 case 3:case 4:case 21:case 22:{
 float open=page==3?.055*s:page==4?.055+.945*smooth(t*1.65):page==21?1:1-smooth(t*1.7);
 set3(0,1.92,-2.5,.11-.16*t,-.06,page==3?10-3*t:page==4?7+.8*t:page==21?7.8:7.8-1.4*t,226,1);gate(open);fire=1;
 if(page==4||page==21){
 float a=page==4?smooth((t-.14)*1.16):1-s;
 float z=-5.1+4.82*a;
 cast3(28,0,.38+.12*sinf(n*.48),z,1.38,0,COMMAND,0,0);
 for(int i=-1;i<=1;i+=2)cast3(29,1.41*i,0,z-.71,1.1,-.27*i,PACE,n,3);
 if(page==21)flare3(194,118,177,0x55fcee,s*.81);}
 if(page==22)flare3(192,95,177,0xffd76a,.91*expf(-sq(13*(t-.604))));
 break;}
 case 5:set3(0,2.08,0,.32-.47*t,-.14,2.63-.95*t,269,1);gate(1);fire=1;
 cast3(28,0,0,0,1.29,-.28,COMMAND,0,0);firelight(vec(0,2.19,.25),.38,0xfa270b,.35);break;
 case 6:set3(0,1.22,0,.42-.52*t,.026,6.22+.46*t,271,1);gate(1);fire=1;
 for(int i=-2;i<=2;i++)cast3(29,1.2*i,0,1.96*t-1.15*abs(i),1,0,PACE,n+i,3);
 cast3(28,0,1.06,-1.91+t,1.35,0,STILL,0,0);break;
 case 7:set3(.6-1.35*t,1.2,0,-.81+.5*t,-.07,4.36,230,2);fort(0);
 for(int i=-2;i<=2;i++)cast3(i%2?7:22,1.05*i,0,.92*t,.99,.1,PACE,n+.83*i,1);break;
 case 8:case 9:case 15:case 16:{
 int last=page==16,fall=page==9;
 float arc=page==15?.5:-.56;
 if((page==8&&t>.43)||(page==15&&t<.51)||(last&&t>.45))
  set3(0,last?1.38:1.24,0,arc*(t-.5),-.12, last?4.06-.53*t:2.68+.4*t,254,1);
 else set3(0,last?1.37:fall?.86:1.12,0,arc*(1-2*t),.014+(fall?.23*s:0),last?5.31-.66*t:fall?4.03+.76*s:4.28-.82*t,249,1);fort(1);fire=1;
 float swing=fmodf(age*.81f,1);
 if(page!=9){
  for(int k=0;k<3;k++){
   float iz=-3.58-k*.79;
   cast3(k==0?3:7,-1.08-.64*k,0,iz,1,1.31,STRIKE,fmodf(swing+.21*k,1),1);
   cast3(29,.19-.62*k,0,iz,1,-1.23,STRIKE,fmodf(swing+.21*k+.39,1),3);
  }
  ashes(2.6,-2.99);
 }
 if(page==8||page==15)for(int i=-1;i<=1;i+=2){
 cast3(29,1.4*i,0,-2.63,1,-i*.59,STRIKE,fmodf(.41+swing,1),3);
 cast3(7,2.1*i,0,-2,1,-i*2,DEFEND,0,1);}
 float f=fall?smooth((t-.1)*2.9):0;
 if(fall){shade3(-1,0,1.1*s+.1,0x920923,256);shade3(-1.53,.16,.69*s+.1,0x9d0a25,237);}
 cast3(page>=15?27:22,-.68-.41*f,0,0,1,1.32,f>.01?FALLEN:page==8?DEFEND:STRIKE,fall?f:swing,f>.14?0:page>=15?2:1);
 cast3(last?28:29,.72,0,.03,last?1.4:1.04,-1.36,STRIKE,swing,3);
 if(fall){Vec drop=proj(cam(vec(-.65,1.21,0)));splash(age-.4,drop.x,drop.y);if(f>.4)renderModel(30,matrix(vec(-.52,.14,.61),1.5,-.7,0,.71),NULL,0);}
 if(!fall)flare3(186,96,69,0xffda89,expf(-sq(11*(swing-.5)))*.98);
 if(last)flare3(192,77,237,0xffcb87,1.46*smooth((t-.76)*4.4));break;}
 case 10:set3(.03,1.22,0,-.8+.48*t,.088,5.6,258,2);hills();
 object3(48,0,-.46,-1.34,2.46,0);
 cast3(8,.75,0,-.1,1,2.71,DEFEND,0,3);
 for(int i=0;i<7;i++)cast3(((int[]){19,4,16,25,8,24,17})[i],-.73+.72*(i%2),.12,-.38+1.6*t-.76*(i/2),1,0,PACE,n+i,0);break;
 case 11:set3(0,1.45,0,.67-.39*t,-.04,1.91-.6*t,277,3);hills();cast3(19,0,0,0,1,-.65,BESEECH,t,0);break;
 case 12:set3(0,1.28,0,-.66+.4*t,.08,5.24-.62*t,239,3);object3(33,-5,0,-7,3,.74);
 for(int i=-2;i<=2;i++)cast3(((int[]){17,24,19,16,8})[i+2],i*.91,0,-.68*abs(i),1,-i*.19,BESEECH,t,0);break;
 case 13:case 14:{
 int wide=page==14;
 set3(0,wide?1.35:1.45,0,-.39+.67*t,-.02,wide?4.76-1.17*t:2.46-.48*t,wide?244:298,2);
 fort(1);
 Vec sun=proj(cam(vec(-.36,1.83,-.5)));
 flare3(sun.x,sun.y,106,0xffbc52,.82);
 cast3(27,0,wide?.25*(1-s):.04+.036*cosf(n),0,1,-.13,wide?COMMAND:SPEAK,0,wide?2:0);
 firelight(vec(.71,1.91,.15),1.19,0xffcf79,.25);break;}
 case 17:submerge=s;
 set3(.1,2.19,-6,.35-.62*t,.18+.14*t,17-5*t,239,1);town(.83*s);fire=1;
 for(int i=-3;i<=3;i+=2)if(s<.68)ashes(i,-4.06);break;
 case 18:case 23:case 24:{
 set3(-.63+1.4*t,.76,-.64,-.35+.73*t,.31,page==18?7.4-2.14*t:5.14,255,page==24?2:3);
 fort(1);aftermath();
 if(page==23)cast3(19,-.83+1.14*t,0,.62,1,1.2,PACE,n,0);
 if(page==24){cast3(17,-1.78,0,0,1,.81,BESEECH,0,0);ashes(.18,.78);fire=1;}break;}
 case 19:set3(0,1.31,0,-.59+.37*t,.01,1.97-.49*t,271,3);fort(1);cast3(27,0,0,0,1,.49,STILL,0,0);break;
 case 20:set3(0,1.41,0,-.42+.81*t,-.095,4.1-t,244,3);fort(1);
 cast3(27,0,.18*s,0,1,0,RAISE,s,0);magic(s);flare3(194,96,268,0xfff9bf,smooth((t-.94)*13));break;
 case 25:set3(-.4,1.8,-3,-.32+.38*t,.11,10-3*t,268,0);town(0);
 cast3(8,.41,0,1-1.55*t,1,3.34,PACE,n,0);cast3(19,-.42,0,.7-1.55*t,1,3.14,PACE,n,0);break;
 case 26:set3(-3.35,3.83,-5.3,.15-.41*t,-.05,3.54-1.37*t,292,0);town(0);break;
 case 27:set3(-.3,1.46,0,-.15+.56*t,.01,2.31-1*t,282,3);town(0);cast3(4,-.38,0,0,1,-.67,STILL,0,0);break;
 case 28:set3(.3,1.36,-2.38,.2-.11*t,.043,6+1.8*t,274,3);town(0);cast3(4,-1.12,0,.64,1,2.78,STILL,0,0);break;
 }
 cinders(fire,fire?.97:.51);grade();
}
static void finalScene(){
 // The ending stays at the cave the player reached.
 Img a=maps[3];int x=(a.w-W/2)/2;
 sprite(a,0,0,W,H,x,0,W/2,H/2,0,0);
 camera(168,160,vec(0,.87,0),0,.15,6.1,467,3);portraitView=2;
 actor3(0,vec(0,0,0),1,2.79,STILL,0,0,0,0);composite(7,199,3,0,195);
 glow(333,487,160,0xffac56,129);dust(93,1,1.12,0,0);
}
