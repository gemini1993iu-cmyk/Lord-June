// Keep a single graded frame with the original depth-tested actors.
// Nothing in the world is stepped while the menu has the keyboard.
static U dusk[W*H];
static void captureDusk(){
 world();
 int focusX=hudX(g.x),focusY=hudY(g.y)-42;
 float zoom=framed()?1.40f:1.48f;
 int left=clamp(focusX-688/zoom,0,W-W/zoom),top=clamp(focusY-339/zoom,0,H-H/zoom);
 float cx=(focusX-left)*zoom,cy=(focusY-top)*zoom;
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
  U c=pix[(top+(int)(y/zoom))*W+left+(int)(x/zoom)];
  float r=c>>16&255,gc=c>>8&255,b=c&255;
  float l=.26f*r+.58f*gc+.16f*b;
  float light=.245f+.40f*expf(-sq((x-cx)/312)-sq((y-cy)/229));
  float rays=expf(-sq((y-226)/140))*(.4+.6*expf(-sq((x-730)/380)));
  float vignette=1-.41*sq((x-620)/684)-.42*sq((y-317)/362);
  float s=light*clamp(vignette,.24,1);
  dusk[y*W+x]=rgb(16+(r*.67+l*.51)*s+32*rays,5+(gc*.61+l*.26)*s+10*rays,6+(b*.58+l*.095)*s);
 }
 pm.backdrop=1;
}
static void hotPoint(int x,int y,float r,U c,int alpha){
 for(int j=-ceilf(r);j<=ceilf(r);j++)for(int i=-ceilf(r);i<=ceilf(r);i++){
  float k=clamp(r+.45-sqrtf(i*i+j*j),0,1);if(k>0)box(x+i,y+j,1,1,c,k*alpha);
 }
}
static void arcLine(float x,int y,float strength){
 for(int k=-21;k<=21;k++){
  float d=fabsf((int)x+k-x);
  float a=(.36*expf(-d*.13f)+.53*expf(-d*.42f))*strength;
  box((int)x+k,y,1,1,0xff7529,255*a);
  if(d<2)box((int)x+k,y,1,1,0xfffee9,255*clamp(1.85-d,0,1));
 }
}
static void beam(int x,int y,int w){
 for(int i=-10;i<=10;i++)box(x,y+i,w,1,0xff772a,150*expf(-abs(i)*.38f));
 box(x,y,w,1,0xfff9e4,252);box(x,y+1,w,1,0xffd9a3,140);
}
static void litText(int f,int x,int y,const char *s){
 text(f,x+1,y+2,s,0x251010);
 // Feather a copy of the type alpha, preserving the crisp stems.
 for(const char *p=s;*p;p++){
  int n=*p-32,h=fonts[f].h/6;
  if(n>0&&n<96){
   for(int j=1;j<h-1;j+=3){
    U *src=fonts[f].p+((n/16)*h+j)*fonts[f].w+(n%16)*h;
    for(int i=1;i<h-1;i+=3)if(src[i]>>24>104)glow(x+i-3,y+j-h/2,12,0xff7221,y>560?13:31);
   }
  }
  x+=widths[f][n];
 }
 text(f,x-len(f,s),y,s,0xfff6df);
}
static void pauseRow(int i){
 int y=pauseY(i),dx=(int)trackX(y),end=pauseEnd(i);
 int current=i==pm.row;
 float pulse=.5+.5*sinf(now*3.1);
 for(int j=-24;j<=24;j++){
  int a=abs(j),cut=a<17?0:7-(int)sqrtf(49-(a-17)*(a-17));
  int edge=end-cut;
  box(0,y+j,edge,1,0x1a1010,current?112:147);
  if(current){
   // Strips of light catch the lower lip and rounded outer corner.
   for(int t=0;t<edge;t+=4){
    float k=t/(float)end;
    box(t,y+j,lo(4,edge-t),1,0xff8625,(27+82*sq((j+24)/48.f)+43*k*k+13*pulse)*(.45+.55*k));
   }
   for(int b=0;b<10;b++)box(edge-b-1,y+j,1,1,0xffab4c,90-9*b);
  }
  int border=current?242:84;
  if(a==24)box(0,y+j,edge,1,current?0xffe0a5:0xf5d7bb,border);
  else if(a==23)box(0,y+j,edge,1,current?0xffc978:0xeadabe,border/2);
  box(edge-2,y+j,2,1,current?0xffedbd:0xdbb39f,border);
 }
 if(current){
  for(int j=1;j<=8;j++)box(0,y+24+j,end-5,1,0xff7923,65-8*j);
  glow(end-5,y+19,45,0xff902e,88+32*pulse);
  glow(end-6,y-19,24,0xff9d4c,69);
 }
 const char *label=pauseLabel(i);
 int x=dx+39;
 text(14,x+1,y+2,label,0x1f0e0b);text(14,x,y,label,current?0xfffcee:0xfae9da);
 if(pm.panel==P_SETTINGS&&i<5){
  if(i<3){
   for(int q=0;q<4;q++)box(end-98+q*18,y+2-2*q,13,8+2*q,q<volume[i]?0xffdb94:0x8c7868,q<volume[i]?246:134);
  }else{
   const char *s=(i==3?muted:fs)?"On":"Off";
   text(16,end-26-len(16,s),y,s,0xffd39a);
  }
 }
 if((pm.panel==P_WRITE||pm.panel==P_READ)&&i<pauseCount()-1){
  int ix=i+(pm.panel==P_WRITE);
  const char *s=pm.status[ix]<0?"Unreadable":pm.status[ix]?"Saved":"Empty";
  text(17,end-25-len(17,s),y,s,pm.status[ix]>0?0xffdea2:0xcab6aa);
 }
}
static void pauseSpine(){
 int y1=pauseY(pauseCount()-1)+30;
 for(int y=0;y<H;y++){
  float arc=trackX(y),s=1-.12f*sin(y*.018+now);
  arcLine(arc,y,s);
  if(y>130&&y<=y1&&y%8<5)box((int)arc-13,y,2,1,0xffeaca,214);
 }
 hotPoint(trackX(130)-13,130,2.7,0xffefd6,256);
 hotPoint(trackX(y1)-13,y1,2.7,0xffefd6,256);
 int n=pm.needle,ax=trackX(n)-13;
 glow(ax,n,38,0xff7312,95);
 for(int i=0;i<84;i++){
  float t=i*PI/42;
  hotPoint(ax+roundf(8*cosf(t)),n+roundf(8*sinf(t)),.93,0xfff1ce,226);
 }
 hotPoint(ax,n,2.4,0xffffee,256);
 for(int i=0;i<pauseCount();i++){
  int y=pauseY(i),x=trackX(y);
  int current=i==pm.row;
  glow(x,y,current?47:24,0xff6d1a,current?158:91);
  glow(x,y,17,0xffb05c,129);hotPoint(x,y,current?5.7:4.0,0xfff9e8,256);
 }
}
static void sideText(int x,int y,const char *s,U col){
 text(17,x+1,y+1,s,0x180b0a);text(17,x,y,s,col);
}
static void keyCard(int x,int y,const char *keyName,const char *action,int art){
 int w=hi(34,len(11,keyName)+16);
 // Raised ivory legends on a dark inset key, beside the actual item.
 box(x,y-14,w,32,0x130c10,245);box(x+1,y-14,w-2,28,0xc38f63,255);
 box(x+2,y-12,w-4,24,0x412322,255);box(x+3,y-11,w-6,2,0x724431,250);
 center(11,x+w/2,y,keyName,CREAM);
 if(art>=0)icon(art,x+86,y,33);
 else if(art==-4)sprite(garb,x+60,y-28,52,52,(2+(int)(now*11)%8)*64,(4*suitRow()+1)*64,64,64,0,0);
 else if(art==-1)sprite(garb,x+60,y-28,52,52,(2+(int)(now*6)%8)*64,(4*suitRow()+3)*64,64,64,0,0);
 else if(art==-2)sprite(mariner,x+71,y-15,30,30,0,0,mariner.w,mariner.h,0,0);
 else{
  int xx=x+87;
  line(xx-10,y,xx+10,y,CREAM,2);
  line(xx-10,y,xx-2,y-7,CREAM,2);line(xx-10,y,xx-2,y+7,CREAM,2);
 }
 text(11,x+110,y,action,MILK);
}
static void controlsArt(){
 const char *keys[]={"WASD","E","Shift","Space","F","B","Q","I","Tab","Esc","J","P"};
 const char *verbs[]={"Walk","Interact","Run / roll","Strike","Parry","Shoot","Heal","Inventory","Menu","Back","Secrets","Bells"};
 int art[]={-1,54,-4,heldArt(),shieldArt()<0?2:shieldArt(),fitted(BOW)?stock[fitted(BOW)].art:33,0,71,-2,-3,71,54};
 if(g.zone>=34){
  verbs[1]="Use / bell";verbs[10]="Chart";keys[11]="Hold R";verbs[11]="Retreat";art[11]=54;
 }
 for(int j=0;j<12;j++)keyCard(643+(j%2)*247,222+j/2*39,keys[j],verbs[j],art[j]);
 beam(648,442,456);
 center(11,881,467,"F6 - F8   Volume       M   Mute       F11   Screen",GOLD);
}
static void details(){
 int p=pm.panel,r=pm.row;
 if(!p||(r==pauseCount()-1&&p!=P_CONFIRM))return;
 int slot=p==P_READ?r:p==P_WRITE?r+1:p==P_CONFIRM&&(pm.confirm==RESTORE||pm.confirm==OVERWRITE||pm.confirm==RETRY)?pm.slot:-1;
 if(p!=P_BOOK&&!(p==P_SETTINGS&&r==5)&&slot<0)return;
 // A shadowed margin leaves the far side of the scene visible.
 for(int x=540;x<W;x+=3){
  float k=220*smooth((x-540)/156.f);
  box(x,136,3,295,0x150906,k);
  for(int f=0;f<76;f++){
   float alpha=k*smooth(f/76.f);
   box(x,60+f,3,1,0x150906,alpha);box(x,506-f,3,1,0x150906,alpha);
  }
 }
 int x=662,y=169;
 char b[128];const char *head=slot>=0?"Record":pauseLabel(r);
 litText(18,x,y,head);beam(x,y+27,420);y+=65;
 if(slot>=0){
  if(pm.status[slot]!=1){sideText(x,y,pm.status[slot]?"The record cannot be read.":"This page is still blank.",MILK);return;}
  Save s=pm.record[slot];
  sprintf(b,"Chapter %s    /    %s",s.zone>=34?"II":"I",areaName(s.zone));sideText(x,y,b,MILK);
  sprintf(b,"June    %d / %d health        %s",s.hp,s.maxhp,money(s.copper));sideText(x,y+42,b,GOLD);
  wrap(17,x,y+92,s.zone>=34?s.finished?"The Gate of Morada remains shut.":"Follow the herd into the depths.":s.mission>=3?"Follow the tracks to Lorkarada.":s.mission==2?"Ask after the herd in Mondu.":s.guard==2?"Head east on the King's errand.":s.mission?"Train with Sir Alden.":jobGoal(&s),410,27,MILK,1);
 }else if(p==P_SETTINGS){
  controlsArt();
 }else if(!r){
  const char *objective=g.zone>=34?"The Descent    /    J for cave chart":g.mission>=3?"Find the Cave of Lorkarada.":g.mission==2?"Learn what took the cattle of Mondu.":g.guard==2?"Take the King's Way east to Mondu.":g.mission?"Meet Sir Alden in the King's Hall.":jobGoal(&g);
  if(!g.mission&&g.zone<28){
   char rank[104];sprintf(rank,"%d / 15    %s",g.jobs,g.jobs<15?warrants[g.jobs].title:"Royal audience");
   sideText(x,y,rank,GOLD);
  }else sideText(x,y,objective,GOLD);
  wrap(17,x,y+42,!g.mission&&g.zone<28?objective:goal(),432,27,MILK,1);
  sprintf(b,"June   %d/%d HP   /   %d cordials   /   %s",g.hp,g.maxhp,g.potion,money(g.copper));sideText(x,y+122,b,MILK);
 }else if(r==1){
  const char *errands[]={g.page==3?"Charter restored":g.page==2?"Return the leaf to the archivist":g.page?"Seek the leaf in the kitchen":"Visit the archivist",g.warningSent==2?"Captain warned":g.warningSent?"Warn Brann at the gate":"Speak to the cook",g.pin==2?"Wheel repaired":g.pin?"Bring the pin to Edrin in the market":"Seek the castle smith",g.song==2?"The silver reed":g.song?"Play the chapel prayer":"Visit the chapel",g.vigil==2?"Vigil kept at the well":g.vigil?"Bring the token to Mondu well":""};
  const char *giver[]={"Orin","Bess","Hobb","Linnet","Iven"};
  each(i,errands)if(*errands[i]){
   sprintf(b,"%s    /    %s",giver[i],errands[i]);sideText(x,y+31*i,b,MILK);
  }
  int count=0;for(int i=0;i<7;i++)count+=(g.secret>>i)&1;
  sprintf(b,"Portraits  %d / 4      Secrets  %d / 9",portraitCount(),count+extraCount());sideText(x,y+163,b,GOLD);
 }else if(r>=3){
  int k=r-3,step=g.favour[k];
  sideText(x,y,errand[k].name,GOLD);
  sprintf(b,"June & %s    /    %s",((const char*[]){"Orin","Linnet","Bess","Hobb"})[k],
      step==3?"Sworn friends":step==2?"Trusted friends":befriended(k)?"Friends":"Acquaintances");
  sideText(x,y+34,b,MILK);
  wrap(17,x,y+76,favourHint(k),410,26,MILK,1);
  if(step>=2){
   sprintf(b,"%d%s",step==3?(errand[k].pay+1)/2:errand[k].pay,strchr(errand[k].reward,' '));
   sideText(x,y+165,b,GOLD);
  }
 }else{
  const char *clues[]={g.bell==2?"Clover's bell returned":g.bell?"Clover's bell":"",g.witness?"Mara heard her own voice":"",g.tracks?"Sunken hoofprints":"",g.page==3?"The tunnel under the well":g.clue?"The empty cart":"",g.shrine?"Blessing of Omnia":"",g.judgment==3?"Left him to bleed":g.judgment==2?"A prisoner for the watch":g.toll==3?"The robber spared":g.toll?"Safe passage":""};
  int k=0;each(i,clues)if(*clues[i])sideText(x,y+32*k++,clues[i],MILK);
  if(!k)sideText(x,y,"No clues gathered yet.",SILVER);
 }
}
static void drawPause(){
 if(!pm.backdrop)captureDusk();
 memcpy(pix,dusk,sizeof pix);
 for(int i=0;i<32;i++){
  float t=pm.elapsed*(7+12*rng(i*5));
  int x=510+610*rng(2*i)+13*sin(now*.53+i);
  int y=H-fmodf(t+H*rng(i+170),H);
  int k=95+56*sin(now*1.3+i);
  glow(x,y,8,0xed6d27,k/2);hotPoint(x,y,rng(i+7)+.45,0xffce83,k);
 }
 fog(0,125,0x190801,133,1);fog(405,H-405,0x130806,174,0);
 const char *heading=((const char*[]){"Menu","Journal","Save","Load","Options","Confirm"})[pm.panel];
 int stop=(int)trackX(106);
 litText(15,stop-15-len(15,heading),81,heading);beam(0,106,stop);
 for(int i=0;i<pauseCount();i++)pauseRow(i);
 pauseSpine();details();
 const char *place=areaName(g.zone);
 const char *ch=g.zone>=34?"Chapter II":"Chapter I";litText(16,W-33-len(16,ch),489,ch);
 litText(14,W-32-len(14,place),528,place);
 for(int y=559;y<H;y++){
  int start=685-(y-559);
  box(start,y,W-start,1,0x0c090b,221);arcLine(start,y,.76);
 }
 beam(685,559,W-685);
 const char *help=pauseHint();int f=len(16,help)>454?17:16;
 litText(f,886-len(f,help)/2,601,help);
}
