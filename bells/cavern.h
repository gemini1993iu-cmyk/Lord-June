static int X(float),Y(float);
// The returning calls occupy a different range and stereo position from
// June. Keep the foreground intelligible as a warning reaches its peak.
static void cavernMix(int i){
 static int last=-1;
 if(last!=i){
  last=i;
  for(int j=5;j<countof(voices);j++)if(voices[j].id>=139)voices[j].target=0;
 }
 int battle=pit.fighting;
 float hush=menu?.45f:battle&&fight.wind>0?.53f:1;
 int track=battle?38:(int[]){0,37,148,4,150,4}[i];
 int bed=(int[]){146,147,128,149,131,151}[i];
 scoreLoop(battle?GUARDIAN_CUE+i:34+i,track,hush*(battle?(fight.phase?.53:.44):i==2||i==4?.29:(clips[SOUNDS+34+i].n||playlist.count)?.30:i==0?0:.112));
 loop(1,bed,hush*(battle?.14:.38));
 if(!voices[4].loop)voices[4]=(Voice){99,0,0,0,1};
 voices[4].target=i==2?.36*hush*smooth(1-fabsf(g.y-430)/212):0;
 caveSend=menu?.08:battle?.13:(float[]){.21,.14,.28,.17,.24,.33}[i];
 caveTail=battle?.62f:(float[]){.76,.61,.83,.7,.82,.87}[i];
 if(battle||menu)return;
 if(i==5&&pit.rumble<=dt&&dist(g.x,g.y,600,358)<220){
  soundAt(145,.25,.57)->speed=.59;
  soundAt(160,.23,-.48)->speed=.67;
  return;
 }
 float d=landmark(i,4);
 if(!pit.impact&&g.beastHP&&d<282){
  pit.impact=1;
  cryOut(i,.17,clamp((pit.x-g.x)/285,-.68,.68),1.84,.61);
 }
 if(pit.rumble<=dt){
  // A reflection from the wrong side of the passage.
  float p=sinf(clockgame*2.6+i)>.0?.67:-.67;
  soundAt((int[]){145,142,144,141,145,142}[i],.16,-p)->speed=.68+.27*rng((int)clockgame+i);
 }
}
static void caveLight(int i){
 // Sample the walls around the lantern, storing the first obstruction
 // per direction. Soft edges beyond the rim keep junctions readable.
 static int angle[206][390];static int ready;
 if(!ready){for(int y=-102;y<=102;y++)for(int x=-194;x<=194;x++)
  angle[y+102][x+194]=((int)(512+atan2f(y,x)*256/PI))&511;
  ready=1;}
 float rays[512];Img mask=masks[i+34];
 for(int j=0;j<512;j++){
  float a=j*PI/256,dx=cosf(a),dy=sinf(a);
  int k=20;
  for(;k<211;k+=5){
   int x=g.x+dx*k,y=g.y+dy*k;
   if((unsigned)x>=mask.w||(unsigned)y>=mask.h||(mask.p[y*mask.w+x]&255)==255)break;
  }
  rays[j]=2*k+37;
 }
 float flick=(1-.26*smooth(pit.cold))+.026*sinf(clockgame*7)+.015*sinf(clockgame*15.3);
 int px=X(g.x),py=Y(g.y)-36;
 for(int y=0;y<rh;y+=4)for(int x=0;x<rw;x+=4){
  int dx=x-px,dy=y-py;
  float d=sqrtf(dx*dx+dy*dy);
  float rim=rays[angle[(int)clamp(dy/8+102,0,204)][(int)clamp(dx/8+194,0,388)]];
  float light=smooth(1-d/465.f)*(.4+.6*smooth((rim+58-d)/101))*flick;
  float facing=dx*(g.face==3?1:g.face==1?-1:0)+dy*(g.face==2?1:g.face==0?-1:0);
  light=hi(light,smooth(1-d/185.f));
  light+=.28*smooth((facing-.68*d)/77)*smooth((rim+110-d)/155);
  float fall=sq((x-rw/2)/(float)(rw/2))+sq((y-rh/2)/(float)(rh/2));
  float f=clamp(.53-.18*fall+light*.64,.15,1.14);
  if(i==5&&g.y<520)f=hi(f,.74-.12*fall);
  // A lit script and the amber evidence remain guides outside the beam.
  for(int j=1;j<=2;j++){
   float o=sq((x-X(deepSites[i][j][0]))/184.f)+sq((y-Y(deepSites[i][j][1])+70)/170.f);
   if(o<1)f=hi(f,.43+.41*sq(1-o));
  }
  for(int v=0;v<4;v++){
   U *p=targetPixels+(y+v)*rw+x;
   for(int u=0;u<4;u++){
    U c=p[u];p[u]=rgb((c>>16&255)*f*(.83+.26*light)+3,(c>>8&255)*f+2,(c&255)*f*(1.19-.26*light)+10);
   }
  }
 }
 // Eyes retreat as the beam reaches the edge of a crevice.
 for(int j=0;j<71;j++){
  int u=60+1080*rng(j+314*i+172),v=52+(mask.h-95)*rng(1471+j*38);
  if((mask.p[v*mask.w+u]&255)!=255)continue;
  int x=X(u),y=Y(v);
  if(x<20||y<20||x>=rw-20||y>=rh-24)continue;
  float t=sin(clockgame*1.28+j*93.7);
  if(t>.08&&dist(g.x,g.y,u,v)>142){
   glow(x,y,25,0xff4221,86*t);
   for(int k=-1;k<=1;k+=2)box(x+8*k-3,y,6,t>.42?3:1,0xffac61,229*t);
  }
 }
 for(int k=0;k<16;k++){
  float t=fmodf(clockgame*.085f+rng(k+31),1);
  int x=rw*rng(69*k+17)+40*sinf(t*5+k),y=rh*t;
  int r=80+88*rng(k+23);
  glow(x,y,r,0x748294,(int)(13*sin(t*PI)));
 }
}
