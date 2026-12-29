// Carve a relief into the doors once at load time. The same surface travels
// on each leaf. Even the wet highlights split at the seam.
static Img iron;
static void forgeGate(void){
 Img sigil=load("devourer.png");
 iron=(Img){384,382,calloc(384*382,4)};
 if(!iron.p||sigil.w!=256||sigil.h!=256)abort();
 byte h[256][256]={0};
 for(int y=1;y<255;y++)for(int x=1;x<255;x++)
  if((sigil.p[y*256+x]&255)>80)h[y][x]=24;
 free(sigil.p);
 for(int k=1;k<=23;k++)
  for(int y=1;y<255;y++)for(int x=1;x<255;x++)
   if(h[y][x]>k&&(h[y][x-1]<k||h[y][x+1]<k||h[y-1][x]<k||h[y+1][x]<k))h[y][x]=k;
 for(int y=0;y<382;y++)for(int x=0;x<384;x++){
  int l=x-192,r=y-176;
  float d=sqrtf(l*l+r*r);
  float grain=rng((y/3)*2048+x/3),rust=rng((y/10)*601+x/9);
  U wood=morada.p[(110+(y%61))*morada.h/516*morada.w+(x+84)*morada.w/552];
  U c=tint(wood,.72,.69,.83);
  if(x%36<3||y==329||y==330)c=0x0f080e;
  if(d<175){
   c=tint(c,.57,.44,.56);
   if(d>148&&d<171){
    float f=19+grain*13+rust*9;
    if(d>168||d<150)f+=31-24*r/175;
    c=rgb(f,f*.77,f*.62);
    float a=atan2f(r,l);
    int s=(int)(256*(a+PI)/PI);
    if(d>152&&d<166&&((s%8==0)||(s%8==2&&d<159)||(s%8==4&&d>158)))c=0x1d1012;
   }
  }
  int u=(x-19)*256/346,v=(y-2)*256/351;
  if(u>0&&u<255&&v>0&&v<255&&h[v][u]){
   float light=(h[v][u+1]-h[v][u-1])*12+(h[v+1][u]-h[v-1][u])*24;
   float f=clamp(56+18*grain+21*rust+light+h[v][u]*2.5-24*r/175.f,24,221);
   if(h[v][u]==1)f*=.45f;
   c=rgb(f,f*.9,f*.76);
  }
  if(abs(l)<4)c=0x090309;
  iron.p[y*384+x]=0xff000000|c;
 }
}
// The name wakes the thing beneath the threshold. Keeping silent drives
// the bolt home again. The second ending leaves a visible wound on return.
static void gateLight(void){
 int cx=X(600),top=Y(134);
 if(cx< -420||cx>=rw+420||Y(413)<0||Y(33)>=rh)return;
 float approach=smooth(1-dist(g.x,g.y,600,358)/272);
 float pulse=.5+.5*sinf(now*2.9+.42*sinf(now*6));
 float open=g.finished==2?smooth(parting/.92f):0;
 if(g.finished==2&&menu!=GATE_ANSWER&&mode!=ENDING)open=1;
 if(g.finished==1&&menu==GATE_ANSWER)open=.13*sinf(PI*clamp(parting/.8f,0,1));
 int gap=roundf(92*open),bottom=top+382;
 sprite(morada,cx-276,Y(67),552,516,0,0,morada.w,morada.h,0,0);
 box(cx-192,top,384,382,0x090207,255);
 // Wet stone under the gate. The trail continues beyond the pool.
 for(int k=0;k<180;k++){
  int i=179-k;
  int x=cx+128*(rng(i+733)-.5)+12*sinf(.3*i);
  int y=bottom+6+powf(rng(i+296),3)*130;
  oval(x,y,4+31*rng(i+231),2+6*rng(i+866),i%7?0x2d0615:0x640f1e,194);
  if(i%6==0)box(x-6,y,9,2,0xff8074,97);
 }
 if(gap){
  for(int i=0;i<34;i++){
   int y=top+12+i*10;
   int x=cx+(2*rng(i+91)-1)*gap*.77;
   oval(x,y,1+gap*.14,12,0x400318,80);
  }
  if(gap>38){
   int y=top+158;
   int lid=(15+4*pulse)*open;
   glow(cx,y,100,0xca1013,109);
   oval(cx,y,55*open,lid,0xa22818,234);oval(cx,y,32*open,lid-2,0xff8d36,255);
   oval(cx+8*sinf(now),y,7,lid,0x140310,255);
   oval(cx+13,y-6,4,3,0xffefad,240);
  }
 }
 for(int side=-1;side<=1;side+=2){
  int w=192-gap,dx=side<0?cx-192:cx+gap;
  sprite(iron,dx,top,w,382,side<0?0:192,0,192,382,0,0);
  int ex=cx+side*(gap+w*49/192),ey=top+147;
  float awake=approach*(.63+.37*pulse)*(1-open);
  glow(ex,ey,88,0xec1006,158*awake);
  oval(ex,ey,14,6,0x990406,233*awake);
  oval(ex,ey,6,5,0xff651a,255*awake);
  oval(ex,ey,2,4,0xffeb99,255*awake);
  for(int j=0;j<5;j++){
   int x=ex+side*(j*4-10);
   int len=29+151*rng(j+side*19);
   for(int k=4;k<len;k+=2)box(x+(int)(2*sinf(k*.12+j)),ey+k,2,3,0x610616,(180-k*.75)*awake);
  }
  for(int k=0;k<15;k++){
   int x=cx+side*(gap+3+(k%4)),y=top+9+k*25;
   box(x-2,y,4,26,0xff3d16,(65+110*awake)*rng(51+k));
   glow(x,y,38,0xd10c05,44*awake);
  }
  for(int n=0;n<2;n++){
   int x=cx+side*352,y=top+65+n*255+(n?-1:1)*(int)(45*sinf(15*.23)-45);
   oval(x,y,22,21,0x0d080e,245);oval(x,y,19,18,0x6a4b46,234);
   oval(x,y,15,14,0x130b0b,255);diamond(x,y,6,0xd19c6b);
  }
  // Black iron chains anchoring the jambs into the rock.
  for(int n=0;n<2;n++)for(int j=0;j<16;j++){
   int x=cx+side*(142+14*j),y=top+65+n*255+(n?-1:1)*(int)(45*sinf(j*.23)-3*j);
   int h=j%2?4:9;
   oval(x,y,15,h+2,0x08060d,249);oval(x,y-1,13,h,0x544041,236);
   oval(x,y,9,h-2,0x0c0812,244);box(x-7,y-h,9,2,0xcba277,147);
  }
 }
 for(int j=0;j<75;j++){
  float t=fmodf(now*(.18+.16*rng(j))+j*.1357,1);
  int x=cx+(rng(j*33)-.5)*405+sinf(t*9+j)*16,y=bottom+16-245*t;
  glow(x,y,10,0xff2512,90*sinf(t*PI));oval(x,y,1,2,0xffac62,223*sinf(t*PI));
 }
 glow(cx,bottom,205,0xe2190b,54+71*open);
}
