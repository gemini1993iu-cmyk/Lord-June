// An oblique, screen-aligned basis on the diamond grid. Follow the space
// between the combatants. The same transform is used for sprites and picking.
static int panX,panY;
static int bx(float x){return 576+panX+roundf(2.08f*x);}
static int by(float y){return 341+panY+roundf(1.03f*y);}
static void wakeDust(int x,int y,float q,int eruption){
 // Uneven gravel in a palm-sized patch, with no relation to attack radius.
 for(int j=0;j<19;j++){
  float f=fmodf(q*3+rng(52+j),1);
  float dx=rng(85+j)*2-1,dy=rng(209+j)*2-1;
  int u=x+dx*(eruption?95*f:21),v=y+dy*(eruption?46*f:10);
  int h=(eruption?82:9)*sinf(f*PI)*(.4f+rng(125+j));
  groundShadow(u,v,6,94);
  diamond(u,v-h,1+(j%3),j%2?0x7b563c:0xb49870);dot(u,v-h-1,0xffddae);
 }
}
static void casting(int i){
 Trial *a=&fight;
 int x=bx(a->bx),y=by(a->by)-65;
 if(a->wind>0){
  float t=1-a->wind/a->span;
  if(a->kind==ERUPT){
   if(t>.19){
    int u=bx(a->marks[0].x),v=by(a->marks[0].y);
    groundShadow(u,v,19+13*t,128*t);
    wakeDust(u,v,t,0);
   }
   return;
  }
  U color=(U[]){0x9c88ff,0xb2ffea,0xffab4c,0xd1ff65,0xffc36c,0xff6e32}[i];
  int u=x+cosf(a->facing)*35,v=y+sinf(a->facing)*18;
  glow(u,v,47+42*t,color,73*t);
  if(a->heavy)glow(u,v,28,color,115*t);
  // Light collects on the creature rather than revealing its target.
  if(a->kind==SILK||a->kind==THORNS||a->kind==QUAKE||a->kind==TALON||a->kind==FEAST){
   for(int r=0;r<a->n;r++){
    Threat p=a->marks[r];int sx=bx(p.x),sy=by(p.y);
    if(i==3)for(int j=0;j<11;j++){
     float w=2.4*j,rad=(12+20*rng(j))*t;
     glow(sx+cosf(w)*rad,sy+sinf(w)*rad*.5-19*t*rng(j+3),6,color,120*t);
    }else if(i==1){
     for(int j=0;j<4;j++){
      int dx=44*rng(j+5)-22;
      glow(sx+dx,sy-62+58*fmodf(t+.26f*j,1),7,0xd4e9df,t*156);
     }
    }else groundShadow(sx,sy,21+36*t,t*199);
   }
  }
  if(i==3||i==5||a->kind==SIPHON)for(int n=0;n<15;n++){
   float f=fmodf(rng(n+32)+t*1.4,1),angle=n*2.413+t;
   int xx=u+cosf(angle)*f*63,yy=v+sinf(angle)*f*64;
   glow(xx,yy,9,color,97*(1-f));
  }
 }
 if(a->fx<=0)return;
 float f=1-a->fx/.34f;
 int tx=bx(a->marks[0].x),ty=by(a->marks[0].y);
 if(a->kind==ERUPT||a->kind==QUAKE||a->kind==TALON){
  for(int j=0;j<24;j++){
   float h=2.39996f*j,r=(28+75*rng(56+j))*sqrtf(f);
   glow(tx+cosf(h)*r,ty+sinf(h)*r*.42,18+f*17,0xcc9670,64*(1-f));
  }
  wakeDust(tx,ty,f,1);return;
 }
 if(a->kind==SWEEP||a->kind==DIVE||a->kind==MAW||a->kind==MARCH){
  edgeBlur(x,y,a->facing,1-f,107,1,0xffb371);return;
 }
 if(a->kind==BREATH){
  for(int p=0;p<a->n;p++)for(int j=0;j<29;j++){
   float q=(j+1)*.033f*smooth(f*2);
   Threat m=a->marks[p];float u=m.x+m.u*q,v=m.y+m.v*q;
   if(screened(m.x,m.y,u,v)||dist(u,v,0,0)>212)break;
   int xx=bx(u),yy=by(v)-54+29*q+12*sinf(j+f*9);
   glow(xx,yy,23+q*29,0xff4c0d,104*(1-f));glow(xx,yy,15,0xffca41,115*(1-f));
  }
 }else if(a->kind==FISSURE||a->kind==THORNS||a->kind==SILK||a->kind==FEAST){
  for(int n=0;n<a->n;n++){
   Threat m=a->marks[n];
   if(m.type==STRIP){
    for(int j=1;j<9;j++)wakeDust(bx(m.x+m.u*j/9),by(m.y+m.v*j/9),f,1);
   }else{
    int xx=bx(m.x),yy=by(m.y);
    for(int j=0;j<10;j++){
     float phase=PI*2*j/10;
     int u=xx+33*cosf(phase),v=yy+15*sinf(phase);
     int h=(38+32*rng(77+j))*sin(f*PI);
     if(i==1)line(x,y,u,v-h,0xe1dfcb,1);
     else{line(u,v,u+9,v-h,0x496535,3);line(u+9,v-h,u+1,v-h+12,0xb8d448,2);}
    }
   }
  }
 }else if(a->kind==SIPHON||a->kind==REEL||a->kind==SHEAR){
  int d=a->kind==SHEAR?2:1;
  for(int j=0;j<d;j++){
   Threat m=a->marks[j];float q=sin(PI*f);
   int xx=bx(m.x+m.u*q),yy=by(m.y+m.v*q)-44;
   if(i==1)line(bx(m.x),by(m.y)-63,xx,yy,0xffebd7,2);
   glow(xx,yy,34,i?0xc1ffe8:0xff3832,122);
  }
 }else for(int j=0;j<54;j++){
  float phase=2.4*j+f,r=(.5f+rng(j+6))*188*f;
  glow(x+r*cosf(phase),y+r*sinf(phase)*.52-50*f,13+j%16,i==3?0xc6dc52:0xacc5dd,103*(1-f));
 }
}
static void combatant(int x,int y){
 Trial *a=&fight;
 int w=walking?2+(int)walkTime%8:(int)(clockgame*1.33)%2;
 int frame=blade>0&&!shooting?swipe(blade):w;
 int lift=0;
 if(a->step>0){
  float k=a->step/.235f;
  x+=(bx(a->dashX)-x)*k;y+=(by(a->dashY)-y)*k;
  lift=33*sin(PI*k);
 }
 if(a->swallowed>0&&a->swallowed<.77)return;
 groundShadow(x+18,y+8,61,115);groundShadow(x,y,43,211);
 if(parry>0||a->burst>0)glow(x,y-60,135,0x52f7ce,133);
 // Render June's fitted layers to one transparent surface so the glove,
 // shield, polearm and bow share the same zoom and motion.
 static U sheet[256*256];memset(sheet,0,sizeof sheet);
 rw=rh=256;targetPixels=sheet;
 body(0,128,166,g.face,frame,a->sting>.28);
 rw=W;rh=H;targetPixels=pix;
 Img hero={256,256,sheet};
 int lunge=blade>0&&!shooting?13*sinf(PI*blade/.39):0;
 int u=x-120+(g.face==3?lunge:g.face==1?-lunge:0),v=y-156-lift+(g.face==2?lunge:g.face==0?-lunge:0);
 if(a->swallowed>0){
  float q=smooth((.92-a->swallowed)/.15f);
  int size=hi(1,240*(1-q));actorImage(hero,x-size/2,y-size*166/256-87*q,size,0,0,256,0);
  return;
 }
 actorImage(hero,u,v,240,0,0,256,0);
 if(parry>0)glow(x,y-54,72,0x9eefff,99);
 if(a->slash>0){
  int id=a->attackId;
  int r=75+item(id).reach*9;
  U c=id==STAFF?0xffbd72:id==CUSTOM?(U[]){0xff9c37,0xa2f6e8,0x65b7ef}[g.pattern/9]:a->combo&&a->combo%3==0?GOLD:0x9bd9fc;
  edgeBlur(x,y-53,a->angle,a->slash/.206f,r,g.face==1||g.face==2?-1:1,c);
 }
 if(shooting&&blade>.2){
  float t=clamp((.39-blade)/.19,0,1);
  int u=bx(a->mark<0?a->bx:pack[a->mark].x),v=by(a->mark<0?a->by:pack[a->mark].y);
  line(x+(u-x)*t,y-48+(v-y)*t,x+(u-x)*(t-.12),y-48+(v-y)*(t-.12),GOLD,4);
 }
}

static void enemyPos(int *x,int *y){
 Trial *a=&fight;
 *x=bx(a->bx);*y=by(a->by);
 if(a->fx>0&&a->kind!=ERUPT){
  float z=smooth((a->fx-.15)/.19);
  *x+=(bx(a->oldX)-*x)*z;*y+=(by(a->oldY)-*y)*z;
 }
}
static void drawOpponent(int i){
 Trial *a=&fight;
 int x,y;enemyPos(&x,&y);
 float k=a->wind>0?1-a->wind/a->span:0;
 int alive=a->finish<=0;
 float t=a->finish>0?smooth(a->finish/.58):1;
 int lift=i==0?25+10*sinf(a->clock*6):0;
 lift+=a->wind>0?(int[]){39,9,0,0,0,0}[i]*smooth(k):0;
 if(i==2&&a->kind==ERUPT&&a->wind>0){
  float depth=smooth(k*5);
  if(depth<1)beastArt(i,x,y,196*(1-depth)+1,a->clock+2,a->facing,0,0,0,0,0);
  return;
 }
 groundShadow(x+23,y+7,i>=4?102:79,102*t);
 groundShadow(x+1,y,i>=4?82:61,(i==0?135:208)*t);
 if(alive){
  glow(x,y-36,112,0xf98242,15+35*k);
  if(a->target==-1)glow(x,y-69,98,0xdecba6,29);
 }
 if(a->wind>0&&(a->kind==QUAKE||a->kind==TALON))y-=62*sin(PI*k*.74);
 if(i>=4){
  int frame=clipFrame(a->pace,a->advance>.03,a->wind,a->span,a->fx*.73f,0,a->clock+2);
  if(!alive)frame=18+(int)clamp((1.43-a->finish)*8,0,7);
  int size=i==4?297:345;
  // Large wings and raised weapons stay below the top trim at the far edge.

  hunter(i==4?7:6,x,y,size,frame,a->facing,a->shock>.145);
 }else{
  int size=(int[]){196,206,210,161}[i];
  if(i==2&&a->kind==ERUPT&&a->fx>0){
   float v=1-a->fx/.34;
   lift+=78*sinf(PI*v);size*=.37+.63*smooth(5*v);
  }
  if(a->swallowed>0){size+=13*sin(a->swallowed*17);lift+=10;}
  if(a->wind>0&&a->kind==SIPHON)lift-=26*k;
  if(a->finish>0)size=hi(1,size*t);
  if(i==3)lift=0;
  float lunge=i==3?0:((a->wind>0?-10*k:0)+sin(PI*hi(0,a->fx)/.34)*18);
  x+=cosf(a->facing)*lunge;y+=sinf(a->facing)*lunge*.52;
  lift=lo(lift,y-34-(int[]){58,69,78,114}[i]*size/128);
  if(size>2)beastArt(i,x,y-lift,size,a->clock+2,a->facing,a->advance>.02,a->pace,a->wind,a->fx,a->shock>.14);
 }
}
static void drawMinion(int i,int j){
 Trial *a=&fight;Minion p=pack[j];int x=bx(p.x),y=by(p.y);
 if((!p.hp&&p.dead<=0)||p.arrival>.34)return;
 int sz=fieldSize(p.art);
 if(p.arrival>0){sz=hi(1,sz*smooth(1-p.arrival/.34));glow(x,y-22,62,0xb7cbfd,62);}
 groundShadow(x+16,y+7,55,107);groundShadow(x+2,y,38,211);
 if(p.wind>0){
  int u=bx(p.u),v=by(p.v);
  float q=1-p.wind/(.85-.045*i);
  glow(x,y-53,46,0xffab4e,68*q);
  if(missiles(p.art)){
   float f=smooth((q-.52)/.48);
   int xx=x+(u-x)*f,yy=y-55+(v-y+55)*f;
   if(p.art!=5)line(xx,yy,xx-(u-x)*.12,yy-(v-y+55)*.12,GOLD,3);
   else glow(xx,yy,29,0xff7044,194);
  }
 }
 if(p.chant>0){
  int u=bx(a->bx),v=by(a->by)-78;
  for(int k=0;k<17;k++){
   float q=fmodf(k/17.f+1.65-p.chant,1);
   int sx=x+(u-x)*q,sy=y-68+(v-y+68)*q-38*sinf(q*PI);
   glow(sx,sy,19,0x3a9174,125);diamond(sx,sy,2,MINT);
  }
 }
 int frame=clipFrame(p.gait,p.moving,p.chant>0?p.chant:p.wind,p.chant>0?1.65:.85-.045*i,p.release,p.dead,clockgame+j);
 int selected=a->target==j;
 if(selected)glow(x,y-52,66,0xffcd9b,40);
 hunter(p.art,x,y,sz,frame,p.heading,p.shock>.145);
 if(!p.hp)return;
 if(down[FOCUS]){
  const char *role=p.chant>0?"Mending":p.wind>0?"Striking":j==a->guardId?"Guard":p.art==5?"Cantor":missiles(p.art)?"Volley":j==a->leadId?"Hunter":"Flank";
  int label=hi(98,y-122),w=len(20,role)+16;
  box(x-w/2,label-12,w,24,0x130e17,201);title(20,x,label,role,CREAM);
 }
 if(selected||down[FOCUS]||p.hp<guardHP(i)){
  int ty=hi(down[FOCUS]?113:87,y-105);
  box(x-27,ty-1,54,6,0x261316,233);rect(x-25,ty,50*p.hp/guardHP(i),3,0xe16e42);
 }
}
#include "battle_hud.h"
static void drawTrial(int i){
 Trial *a=&fight;Img bg=rings[i];foot=0;
 panX=clamp(-(a->x+a->bx)*.145,-44,44);panY=clamp(-(a->y+a->by)*.087,-24,24);
 if(a->kind==ERUPT&&a->fx>0){panY+=roundf(7*sin(67*a->fx)*a->fx/.34);panX+=roundf(4*cos(58*a->fx)*a->fx/.34);}
 if(i>=4)panY=hi(panY,clamp((i==5?-.48:-.26)*a->by,0,35));
 sprite(bg,0,0,W,H,72-panX,36-panY,W,H,0,0);
 for(int j=-1;j<=1;j+=2){
  int x=576+j*432+panX,y=panY+(j<0?191:155);
  glow(x,y,119,0xff7424,36+16*sin(clockgame*8+j));
  for(int k=0;k<17;k++){
   float q=fmodf(clockgame*.65+rng(k+8),1);
   diamond(x+32*sin(1.3*k+2*q),y-q*110,1+(k%2),mix(0xffde82,0xa65722,235*q));
  }
 }
 for(int j=-2;j<PACK_MAX;j++){
  if(j>=0&&(!pack[j].hp||pack[j].arrival>0))continue;
  if(j==-1&&a->kind==ERUPT&&a->wind>0)continue;
  if(j==-2&&(a->swallowed>0||a->step>0))continue;
  int x=bx(j==-2?a->x:j==-1?a->bx:pack[j].x),y=by(j==-2?a->y:j==-1?a->by:pack[j].y);
  for(int k=1;k<=8;k++)groundShadow(x+(x>576?-1:1)*k*4,y+k*3,22+k,34-k*3);
 }
 casting(i);
 int xx,yy;enemyPos(&xx,&yy);
 int order[4+PACK_MAX]={0,1,2,3,4,5,6,7,8},n=4+packSize(i);
 float z[4+PACK_MAX]={a->step>0?a->y+(a->dashY-a->y)*a->step/.235f:a->y,(yy-341-panY)/1.03f,coverY(0),coverY(1),pack[0].y,pack[1].y,pack[2].y};
 for(int j=0;j<packSize(i);j++)z[4+j]=pack[j].y;
 for(int j=1;j<n;j++)for(int k=j;k>0&&z[order[k]]<z[order[k-1]];k--){int t=order[k];order[k]=order[k-1];order[k-1]=t;}
 for(int j=0;j<n;j++){
  int id=order[j];
  if(!id)combatant(bx(a->x),by(a->y));
  else if(id==1)drawOpponent(i);
  else if(id<4){
   int x=bx(coverX(id-2)),y=by(coverY(id-2));
   groundShadow(x+15,y+8,87,115);groundShadow(x-6,y+5,68,206);
   // When a column passes in front of an actor, fade it without moving its collider.
   int fadeObject=0;
   for(int r=0;r<n;r++)if(r!=2&&r!=3&&(r<4||pack[r-4].hp)){
    float tx=r==0?a->x:r==1?a->bx:pack[r-4].x;
    if(z[r]<z[id]&&z[id]-z[r]<139&&fabsf(tx-coverX(id-2))<42)fadeObject=1;
   }
   if(fadeObject){
    U temp[156*218];
    for(int k=0;k<156*218;k++){
     U c=pillars.p[(k/156)*pillars.w+i*156+k%156];
     temp[k]=(c&0xffffff)|((c>>26)<<24);
    }
    sprite((Img){156,218,temp},x-78,y-182,156,218,0,0,156,218,id==3,0);
   }else sprite(pillars,x-78,y-182,156,218,i*156,0,156,218,id==3,0);
  }else drawMinion(i,id-4);
 }
 if(a->shock>0||a->burst>0||a->sting>0){
  int self=a->sting>0;float t=self?1-a->sting/.37:a->burst>0?1-a->burst/.57:1-a->shock/.19;
  int x=bx(self?a->x:a->bx),y=by(self?a->y:a->by)-65;
  if(a->burst>0){glow(x,y,182,0x44fac4,117*(1-t));glow(x,y,248*t+1,0x6dffd4,58*(1-t));}
  for(int j=0;j<13;j++){
   float e=j*2.4,r=t*(41+112*rng(j*5+9));
   int u=x+r*cosf(e),v=y+r*sinf(e);
   line(u,v,x+(r*.78)*cosf(e),y+(r*.78)*sinf(e),j%3?GOLD:MILK,1+j%2);glow(u,v,13,GOLD,84*(1-t));
  }
 }
 each(j,a->calls)if(a->calls[j].left>0){
  Cry c=a->calls[j];if(!c.n&&(!c.label[0]||!strcmp(c.label,"HIDDEN")))continue;
  char s[20];snprintf(s,sizeof s,"-%d",c.n);
  int x=clamp(bx(c.x)+(j%2?38:-38),55,W-55),y=hi(77,by(c.y)-82-75*(.75-c.left));
  title(c.n?1:21,x,y,c.n?s:c.label,c.color);
 }
 // One ambient bounce across floor, columns and live sprites.
 U wash=(U[]){0x613724,0x4a171a,0x26394d,0x4a361b,0x42233f,0x5a2615}[i];
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
  int edge=14+((x-576)*(x-576)+(y-324)*(y-324))/7000;
  U *p=pix+y*W+x;*p=mix(mix(*p,wash,20),0x0a0a19,edge);
 }
 trialHUD(i);
}
