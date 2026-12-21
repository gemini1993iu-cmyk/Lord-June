// Orthographic projection of a 207-unit fighting circle. All danger
// contours use the inverse of this projection and the collision SDF.
static int bx(float x){return 576+roundf(2.2f*x);}
static int by(float y){return 348+roundf(.98f*y);}
static void comic(int x,int y,int size,const char *s,U color,int tilt){
 int w=0;for(const char *q=s;*q;q++)if((unsigned)(*q-32)<96)w+=advances[*q-32]*size/64;
 int t=x-w/2;
 for(int layer=0;layer<2;layer++){
  int u=t;
  for(const char *q=s;*q;q++){
   int j=*q-32;if((unsigned)j>=96)continue;
   int v=y-size/2-(u-x)*tilt/100;
   if(j)for(int k=0;k<(layer?1:4);k++){
    int a=layer?0:(int[]){-2,2,1,-1}[k],b=layer?0:(int[]){1,1,-2,3}[k];
    sprite(shout,u+a,v+b,size,size,j%16*64,j/16*64,64,64,0,layer?color:0x150d18);
   }
   u+=advances[j]*size/64;
  }
 }
}
static void brush(int x,int y,int w,int h,U color,int slope){
 for(int j=0;j<h;j++){
  int p=(h/2-j)/3,u=x+p-19*rng(j*13),v=x+w+p+14*rng(j+3);
  int z=y+j;
  if(slope)for(int k=u;k<v;k++)dot(k,z-(k-x)*slope/100,color);
  else rect(u,z,v-u,1,color);
 }
}
static void ellipseStroke(int x,int y,int r,U c,int w){
 int u=x+r,v=y;
 for(int j=1;j<=72;j++){
  float a=j*PI/36;int s=x+r*cosf(a),t=y+.445*r*sinf(a);
  line(u,v,s,t,c,w);u=s;v=t;
 }
}
static void stampEnemy(int i,int x,int y,int size,float t,int hurt,int mirror){
 // Registration points in the source pack are bottom centres.
 int f=i==0?(int[]){0,1,2,1}[(int)(t*11)%4]:i==5?(int[]){0,1,2,3,4,3,2,1}[(int)(t*10)%8]:(int)(t*8)%6;
 int u=x-size/2,v=y-size*123/128;
 for(int j=0;j<4;j++)
  sprite(fiends,u+(j==0?-3:j==1?3:0),v+(j==2?-3:j==3?3:0),size,size,128*f,i*128,128,128,mirror,0x130a18);
 sprite(fiends,u,v,size,size,128*f,i*128,128,128,mirror,hurt?0xffdec1:0);
}
static void paintThreat(int i){
 Trial *a=&fight;
 float t=a->wind>0?1-a->wind/a->span:1;
 if(a->wind<=0&&a->fx<=0)return;
 // Sample every other pixel. Hatching stays on the dangerous side.
 for(int y=142;y<555;y+=2)for(int x=120;x<=1032;x+=2){
  float u=(x-576)/2.2f,v=(y-348)/.98f;
  if(u*u+v*v>207*207)continue;
  float d=1000;
  for(int j=0;j<a->n;j++)d=lo(d,gap(a->marks[j],u,v));
  if(d>0)continue;
  int hatch=abs((x+y*2)%26)<4;
  if(a->wind>0){
   box(x,y,2,2,d>-2.2?0xffefae:hatch?0xff4222:0xb60620,d>-2.2?245:hatch?152:80+89*t);
  }else box(x,y,2,2,d>-4?0xffed94:0xfc4310,clamp(750*a->fx,0,205));
 }
 if(a->fx<=0)return;
 for(int j=0;j<96;j++){
  float u=414*rng(701+j*21)-207,v=414*rng(185+j*41)-207;
  if(u*u+v*v>207*207||!threatened(u,v))continue;
  int x=bx(u),y=by(v);
  int h=(18+98*rng(j+103))*sinf(PI*a->fx/.34);
  if(a->kind==BREATH||a->kind==THORNS){
   U c=a->kind==BREATH?0xff6624:0x90ac35;
   line(x,y,x+11,y-h,c,7);line(x,y,x+8,y-h*.79,0xffe768,3);
  }else{
   line(x,y,x-4,y-h/2,0xbb3e15,3);diamond(x-5,y-h/2,4,GOLD);
  }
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
  for(int j=1;j<13;j++){
   int u=x+(bx(a->dashX)-x)*j/12,v=y+(by(a->dashY)-y)*j/12;
   box(u-18,v-32-j%4*10,32,3,MINT,154-j*11);
  }
 }
 oval(x,y,56,18,0x0e0711,151);
 ellipseStroke(x,y,51,0x081319,6);ellipseStroke(x,y,51,parry>0?MILK:MINT,3);
 if(parry>0||a->burst>0)glow(x,y-60,135,0x52f7ce,133);
 // Render June's fitted layers to one transparent surface so the glove,
 // shield, polearm and bow share the same zoom and motion.
 static U sheet[256*256];memset(sheet,0,sizeof sheet);
 rw=rh=256;targetPixels=sheet;
 body(0,128,166,g.face,frame,a->sting>.28);
 rw=W;rh=H;targetPixels=pix;
 // Low-alpha shadows are already projected on the floor.
 for(int j=0;j<256*256;j++)if(sheet[j]&&!(sheet[j]>>24))sheet[j]|=0xff000000;
 Img hero={256,256,sheet};
 int lunge=blade>0&&!shooting?13*sinf(PI*blade/.39):0;
 int u=x-174+(g.face==3?lunge:g.face==1?-lunge:0),v=y-226-lift+(g.face==2?lunge:g.face==0?-lunge:0);
 sprite(hero,u-3,v+3,348,348,0,0,256,256,0,0x140e18);
 sprite(hero,u,v,348,348,0,0,256,256,0,0);
 if(parry>0){
  for(int j=0;j<50;j++)diamond(x+64*cosf(j*.126),y-64+73*sinf(j*.126),2,MINT);
 }
 if(a->slash>0){
  float mid=atan2f(a->by-a->y,a->bx-a->x);
  float t=a->slash/.206;
  for(int k=0;k<46;k++){
   float b=mid+(k/46.f-.5f)*2.8+(t-.5f)*1.8;
   int h=sin(k*PI/46)*(a->combo==3?11:6);
   int s=x+121*cosf(b),p=y-56+68*sinf(b);
   line(s,p,s+h*cosf(b),p+h*sinf(b),a->combo==3?GOLD:0xe1fff4,4);
  }
 }
 if(shooting&&blade>.2){
  float t=clamp((.39-blade)/.19,0,1);
  int u=bx(a->mark<0?a->bx:pack[a->mark].x),v=by(a->mark<0?a->by:pack[a->mark].y);
  line(x+(u-x)*t,y-61+(v-y)*t,x+(u-x)*(t-.12),y-61+(v-y)*(t-.12),GOLD,4);
 }
}
static void drawOpponent(int i){
 Trial *a=&fight;
 int x=bx(a->bx),y=by(a->by),size=(int[]){321,297,289,241,285,318}[i];
 float k=a->wind>0?1-a->wind/a->span:0;
 if(a->fx>0){
  float z=smooth((a->fx-.15)/.19);
  x+=(bx(a->oldX)-x)*z;y+=(by(a->oldY)-y)*z;
 }
 int lift=(i==0||i==5)?26+11*sinf(clockgame*6):0;
 lift+=a->wind>0?(int[]){54,23,0,0,14,38}[i]*k:0;
 if(a->fx>0&&i!=3)lift+=31*sinf(a->fx*PI/.34);
 if(i==2&&a->kind==ERUPT&&a->wind>.19){
  oval(x,y,79,25,0x170e16,214);
  for(int k=0;k<26;k++){
   float r=k*2.4;int u=x+71*cosf(r),v=y+23*sinf(r);
   diamond(u,v-8*fabsf(sinf(k+clockgame*8)),7,0x4b322c);diamond(u,v-3,4,0xc78f67);
  }
  return;
 }
 int height=(int[]){55,70,78,111,91,80}[i]*size/128;
 int top=y-lift-height;
 if(top<66)lift-=66-top;
 if(a->finish>0)size*=smooth(a->finish/1.22);
 oval(x,y,86,26,0x180817,169);
 ellipseStroke(x,y,85,INK,8);ellipseStroke(x,y,85,a->open>0?MINT:0xff4029,4);
 for(int j=0;j<8;j++)diamond(x+85*cosf(j*PI/4),y+38*sinf(j*PI/4),6,GOLD);
 glow(x,y-57,162,a->open>0?0x2bbc93:0xff2d14,a->phase?102:57);
 if(size>5){
  float move=a->wind>0?a->clock*1.48:a->clock;
  stampEnemy(i,x+(int)(hi(0,a->shock)*38*sinf(143*a->shock)),y-lift,size,2+move,a->shock>.13,a->x>a->bx);
 }
}
static void drawMinion(int i,int j){
 Trial *a=&fight;Minion p=pack[j];int x=bx(p.x),y=by(p.y);
 if(!p.hp){
  if(p.dead>0)icon(6,x,y-23-36*sin(p.dead*PI/.78),29);
  return;
 }
 int size=(int[]){134,120,122,101,114,141}[p.art];
 int lift=(p.art==0||p.art==5)?19+7*sinf(now*7+j):0;
 oval(x,y,34,10,INK,139);
 if(p.wind>0){
  int u=bx(p.u),v=by(p.v);
  oval(u,v,75,33,0xf73328,85);ellipseStroke(u,v,75,0xffc482,3);
  ellipseStroke(u,v,75*(1-p.wind/(.85-.045*i)),0xff7d4e,2);
  line(x,y-18,u,v,GOLD,1);
 }
 stampEnemy(p.art,x,y-lift,size,clockgame+j,p.shock>.09,a->x>p.x);
 int t=y-lift-(int[]){72,83,91,103,92,101}[p.art];
 // Use compact badges at contact. Keep labels clear of June's head and
 // the guardian silhouette, even when several creatures converge.
 if((abs(bx(a->x)-x)<119&&abs(by(a->y)-t-63)<114)||
    (abs(bx(a->bx)-x)<164&&abs(by(a->by)-t-84)<142)){
  int v=y+13;
  if(abs(bx(a->x)-x)>52||abs(by(a->y)-v-65)>81){
   rect(x-25,v,50,7,INK);rect(x-24,v+1,48*p.hp/guardHP(i),4,0xf54d34);
  }
  return;
 }
 t=hi(126,t);
 char label[42];sprintf(label,"%s   Lv %d",broodName[i],levelAt(i)-1);
 int w=len(0,label)+20;
 rect(x-w/2,t-18,w,30,0x1b101b);center(0,x,t-4,label,CREAM);
 rect(x-w/2,t+12,w,5,0x421726);rect(x-w/2,t+12,w*p.hp/guardHP(i),4,0xf0543b);
}
static void trialHUD(int i){
 Trial *a=&fight;char t[100];
 fog(0,110,0x0d0710,208,1);
 // Both combatants retain names, level numbers and an explicit health count.
 brush(30,24,306,49,0x190e1a,2);
 brush(826,22,297,49,0x1c0d16,-2);
 sprintf(t,"June    Lv %d",caveRank());comic(112,39,42,t,MILK,3);
 sprintf(t,"%d / %d",g.hp,g.maxhp);comic(283,39,34,t,MINT,3);
 sprintf(t,"%s    Lv %d",below[i].enemy,levelAt(i));comic(936,41,37,t,MILK,-2);
 sprintf(t,"%d/%d",g.beastHP,below[i].hp);comic(1094,42,30,t,0xffc595,-2);
 for(int j=0;j<g.maxhp;j++){
  int w=289/g.maxhp;rect(35+j*w,62,w-4,10,j<g.hp?0x47e3bd:0x573036);
 }
 rect(828,64,288,10,0x4c1522);rect(828,64,288*g.beastHP/below[i].hp,10,0xf13828);
 rect(970,63,3,13,INK);
 for(int j=0;j<3;j++){diamond(47+32*j,93,12,INK);diamond(47+32*j,93,8,a->focus>j?MINT:0x67505a);}
 text(0,134,94,a->focus==3?"E    Ring now":"Bell charge",CREAM);
 title(0,988,94,a->phase==2?"III    Last stand":a->phase?"II    Enraged":"I    Hunting",GOLD);
 if(a->wind>0){
  brush(409,26,336,46,0x210b1a,1);
  brush(426,28,296,36,a->heavy?0x9d131a:0xa33624,1);
  sprintf(t,"%s    /    %s",moves[a->kind],a->heavy?"Dodge!":"Parry!");
  comic(575,46,38,t,MILK,3);
  rect(436,70,280,7,0x451624);rect(436,70,280*(1-a->wind/a->span),7,0xffedaa);
  if(!a->heavy)rect(436+280*(1-.225/a->span),67,3,14,MINT);
 }else if(a->open>0)comic(576,54,46,"Strike now!",MINT,4);
 else if(pit.snare>0)comic(576,54,37,"Snared! Shift to roll",GOLD,3);
 else if(a->stagger>0&&down[PARRY])comic(576,54,37,"Guard spent",GOLD,3);
 fog(H-117,117,0x090610,222,0);
 int ids[]={heldArt(),shieldArt()<0?26:shieldArt(),50,fitted(BOW)?item(fitted(BOW)).art:33,0,48};
 const char *keys[]={"Space","F","Shift","B","Q","E"};
 const char *names[]={"Strike","Parry","Evade","Shoot","Drink","Bell"};
 float cool[]={post/.64f,lockout/.66f,roll/.97f,fitted(BOW)?post/1.12f:1,!g.potion,1-a->focus/3.f};
 for(int j=0;j<6;j++){
  int x=304+j*109,y=588;U c=cool[j]>0?0x766373:j==5?MINT:GOLD;
  diamond(x,y,37,INK);diamond(x,y,34,c);diamond(x,y,32,0x28111f);
  if(j==5){Img im=exhibit[12];sprite(im,x-17,y-20,34,34,0,0,im.w,im.h,0,0);}
  else icon(ids[j],x,y-2,39);
  if(cool[j]>0)for(int k=0;k<clamp(cool[j],0,1)*62;k++){int w=31-abs(31-k);box(x-w,y+31-k,2*w,1,INK,182);}
  if(j==4){sprintf(t,"%d",g.potion);comic(x+24,y-13,26,t,MILK,0);}
  if(j==5){sprintf(t,"%d/3",a->focus);comic(x+33,y-13,24,t,MINT,0);}
  comic(x,609,26,keys[j],MILK,0);title(0,x,634,names[j],c);
 }
 title(0,132,596,"I    Inventory",CREAM);title(0,132,625,"Esc    Pause",SILVER);
 title(0,1008,596,"Hold R    Retreat",CREAM);
 if(a->run>0)rect(932,618,152*a->run/.9f,5,GOLD);
 if(notice>0){box(306,509,540,32,INK,223);title(0,576,525,toast,MILK);}
 if(a->combo>1&&a->chain>0&&struck){sprintf(t,"%d HIT",a->combo);comic(83,164,45,t,GOLD,13);}
}
static void drawTrial(int i){
 Trial *a=&fight;Img bg=rings[i];foot=0;
 sprite(bg,0,0,W,H,0,0,bg.w,bg.h,0,0);
 for(int j=-1;j<=1;j+=2)glow(576+j*402,128,106,0xff7424,36+16*sin(clockgame*8+j));
 for(int j=0;j<66;j++){
  int x=1152*rng(j*19)+12*sin(j+clockgame),y=648-fmodf(rng(j*27)*648+clockgame*(9+j%23),648);
  diamond(x,y,j%3,j%2?hue[i]:GOLD);
 }
 paintThreat(i);
 // Sort by contact points, including charging enemies.
 int order[5]={0,1,2,3,4},n=2+packSize(i);
 float z[5]={a->y,a->by,pack[0].y,pack[1].y,pack[2].y};
 for(int j=1;j<n;j++)for(int k=j;k>0&&z[order[k]]<z[order[k-1]];k--){int t=order[k];order[k]=order[k-1];order[k-1]=t;}
 for(int j=0;j<n;j++){
  int id=order[j];if(!id)combatant(bx(a->x),by(a->y));else if(id==1)drawOpponent(i);else drawMinion(i,id-2);
 }
 if(a->shock>0||a->burst>0||a->sting>0){
  int self=a->sting>0;float t=self?1-a->sting/.37:a->burst>0?1-a->burst/.57:1-a->shock/.19;
  int x=bx(self?a->x:a->bx),y=by(self?a->y:a->by)-65;
  if(a->burst>0){glow(x,y,182,0x44fac4,117*(1-t));ellipseStroke(x,y,280*t,MINT,4);}
  for(int j=0;j<23;j++){
   float e=j*2.4,r=t*(41+112*rng(j*5+9));
   int u=x+r*cosf(e),v=y+r*sinf(e);
   line(u,v,x+(r*.64)*cosf(e),y+(r*.64)*sinf(e),j%3?GOLD:MILK,2+j%3);
  }
 }
 each(j,a->calls)if(a->calls[j].left>0){
  Cry c=a->calls[j];char s[48];sprintf(s,"%s",c.label);
  if(c.n)snprintf(s,sizeof s,"%s  -%d",c.label,c.n);
  int x=clamp(bx(c.x)+(j%2?65:-65),92,W-92),y=hi(122,by(c.y)-106-88*(.75-c.left));
  comic(x,y,42+17*smooth((c.left-.49)/.23),s,c.color,14);
 }
 trialHUD(i);
 if(a->clock<0||a->phaseTime>0||a->finish>0){
  int dead=a->finish>0;
  char t[80];sprintf(t,"%s",dead?"Felled":a->phaseTime>0?(a->phase==2?"Last stand!":"Enraged!"):below[i].enemy);
  int y=dead?301:239;
  brush(234,y-10,632,99,0x150d17,6);brush(245,y-4,583,81,dead?0x195546:0xa1141e,6);
  comic(563,y+16,79,t,MILK,8);
  if(dead)comic(578,403,42,a->first?"+50 XP    /    Loot dropped":"Loot dropped",GOLD,3);
 }
}
