// An oblique, screen-aligned basis on the diamond grid. Follow the space
// between the combatants. The same transform is used for sprites and picking.
static int panX,panY;
static int bx(float x){return 576+panX+roundf(2.20f*x);}
static int by(float y){return 342+panY+roundf(1.14f*y);}
static void ellipseStroke(int x,int y,int r,U c,int w){
 int u=x+r,v=y;
 for(int j=1;j<=72;j++){
  float a=j*PI/36;int s=x+r*cosf(a),t=y+.518*r*sinf(a);
  line(u,v,s,t,c,w);u=s;v=t;
 }
}
static void paintThreat(int i){
 Trial *a=&fight;
 float t=a->wind>0?1-a->wind/a->span:1;
 if(a->wind<=0&&a->fx<=0)return;
 // Sample every other pixel. Check the same occlusion as the strike.
 for(int y=75;y<605;y+=2)for(int x=56;x<=1096;x+=2){
  float u=(x-576-panX)/2.2f,v=(y-342-panY)/1.14f;
  if(u*u+v*v>207*207)continue;
  float d=1000;
  for(int j=0;j<a->n;j++)d=lo(d,gap(a->marks[j],u,v));
  if(d>0||terrainStops(u,v))continue;

  if(a->wind>0){
   box(x,y,2,2,d>-1.6?0xffaa5d:0x870b19,d>-1.6?150:26+62*t);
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
 oval(x,y,45,16,0x0e0711,151);
 ellipseStroke(x,y,42,0x081319,6);ellipseStroke(x,y,42,parry>0?MILK:MINT,3);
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
 int u=x-142+(g.face==3?lunge:g.face==1?-lunge:0),v=y-184-lift+(g.face==2?lunge:g.face==0?-lunge:0);
 sprite(hero,u-3,v+3,284,284,0,0,256,256,0,0x140e18);
 sprite(hero,u,v,284,284,0,0,256,256,0,0);
 if(parry>0){
  for(int j=0;j<50;j++)diamond(x+64*cosf(j*.126),y-64+73*sinf(j*.126),2,MINT);
 }
 if(a->slash>0){
  float mid=a->angle;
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

static void enemyPos(int *x,int *y){
 Trial *a=&fight;
 *x=bx(a->bx);*y=by(a->by);
 if(a->fx>0){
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
 if(i==2&&a->kind==ERUPT&&a->wind>.19){
  oval(x,y,66,25,0x170e16,214);
  for(int k=0;k<25;k++){
   float r=k*2.4;int u=x+61*cosf(r),v=y+23*sinf(r);
   diamond(u,v-9*fabsf(sinf(k+clockgame*8)),5,0x4b322c);diamond(u,v-3,3,0xc78f67);
  }
  return;
 }
 oval(x+9,y,74,24,0x180817,132*t);
 if(alive){
  ellipseStroke(x,y,71,0x370814,5);ellipseStroke(x,y,71,0xe25536,2);
  if(a->target==-1)ellipseStroke(x,y,78,CREAM,2);
  glow(x,y-36,112,0xfb2811,25+53*k);
 }
 if(i>=4){
  int frame=clipFrame(a->pace,a->advance>.03,a->wind,a->span,a->fx*.73f,0,a->clock+2);
  if(!alive)frame=18+(int)clamp((1.43-a->finish)*8,0,7);
  int size=i==4?310:365;
  // Large wings and raised weapons stay below the top trim at the far edge.

  hunter(i==4?7:6,x,y,size,frame,a->facing,a->shock>.145);
 }else{
  int size=(int[]){276,248,243,187}[i];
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
 if(!p.hp&&p.dead<=0)return;
 int sz=(int[]){209,229,193,239,218,222}[p.art];
 oval(x+7,y,41,15,INK,133);
 if(p.wind>0){
  int u=bx(p.u),v=by(p.v);
  float q=1-p.wind/(.85-.045*i);
  ellipseStroke(u,v,72,0xb23d21,2);
  if(p.art>=4){
   float f=smooth((q-.52)/.48);
   int xx=x+(u-x)*f,yy=y-55+(v-y+55)*f;
   if(p.art==4)line(xx,yy,xx-(u-x)*.12,yy-(v-y+55)*.12,GOLD,3);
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
 if(selected)ellipseStroke(x,y,43,CREAM,3);
 hunter(p.art,x,y,sz,frame,p.heading,p.shock>.145);
 if(!p.hp)return;
 if(selected||down[FOCUS]||p.hp<guardHP(i)){
  int ty=hi(71,y-105);
  box(x-27,ty-1,54,6,0x261316,233);rect(x-25,ty,50*p.hp/guardHP(i),3,0xe16e42);
 }
}
static void trialHUD(int i){
 Trial *a=&fight;char t[96];
 fog(0,87,0x130b14,237,1);
 sprintf(t,"June    /    Lv %d      %d / %d",caveRank(),g.hp,g.maxhp);title(1,159,28,t,CREAM);
 for(int j=0;j<g.maxhp;j++){
  int w=258/g.maxhp;rect(32+j*w,49,w-3,6,INK);rect(33+j*w,50,w-5,4,j<g.hp?0x65dbc0:0x5c3b3e);
 }
 sprintf(t,"%s   Lv %d      %d / %d",below[i].enemy,levelAt(i),g.beastHP,below[i].hp);
 title(1,949,28,t,CREAM);
 rect(785,49,334,6,INK);rect(786,50,332*g.beastHP/below[i].hp,4,0xe25c3d);
 if(a->target>=0&&pack[a->target].hp){
  Minion p=pack[a->target];
  sprintf(t,"%s    Lv %d      %d / %d",species[p.art],levelAt(i)-1,p.hp,guardHP(i));title(1,545,32,t,GOLD);
 }else if(down[FOCUS])title(1,546,32,"Focus",GOLD);
 fog(H-94,94,0x080611,236,0);
 int ids[]={heldArt(),shieldArt()<0?26:shieldArt(),50,fitted(BOW)?item(fitted(BOW)).art:33,0,48};
 const char *keys[]={"Space","F","Shift","B","Q","E"};
 float cool[]={post/.64f,lockout/.66f,roll/.97f,fitted(BOW)?post/1.12f:1,!g.potion,1-a->focus/3.f};
 for(int j=0;j<6;j++){
  int x=304+j*109,y=592;U c=cool[j]>0?0x766373:j==5?MINT:0xcfac71;
  diamond(x,y,32,INK);diamond(x,y,30,c);diamond(x,y,28,0x27171c);
  if(j==5){Img im=exhibit[12];sprite(im,x-15,y-17,30,30,0,0,im.w,im.h,0,0);}
  else icon(ids[j],x,y-1,35);
  if(cool[j]>0)for(int k=0;k<clamp(cool[j],0,1)*54;k++){int w=27-abs(27-k);box(x-w,y+27-k,2*w,1,INK,151);}
  if(j==4){sprintf(t,"%d",g.potion);title(0,x+29,y-11,t,MILK);}
  if(j==5)for(int k=0;k<3;k++)diamond(x+38,y-12+12*k,4,k<a->focus?MINT:0x795e52);
  title(0,x,630,keys[j],MILK);
 }
 title(0,112,603,"C    Target",CREAM);title(0,112,629,"V    Focus",SILVER);
 title(0,1030,603,"I    Inventory",CREAM);title(0,1030,629,"R    Retreat",SILVER);
 if(a->run>0)rect(956,640,152*a->run/.9f,4,GOLD);
 if(notice>0){box(306,522,540,34,INK,223);title(0,576,539,toast,MILK);}
}
static void drawTrial(int i){
 Trial *a=&fight;Img bg=rings[i];foot=0;
 panX=clamp(-(a->x+a->bx)*.145,-44,44);panY=clamp(-(a->y+a->by)*.087,-24,24);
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
 paintThreat(i);
 int xx,yy;enemyPos(&xx,&yy);
 int order[7]={0,1,2,3,4,5,6},n=4+packSize(i);
 float z[7]={a->step>0?a->y+(a->dashY-a->y)*a->step/.235f:a->y,(yy-342-panY)/1.14f,coverY(0),coverY(1),pack[0].y,pack[1].y,pack[2].y};
 for(int j=1;j<n;j++)for(int k=j;k>0&&z[order[k]]<z[order[k-1]];k--){int t=order[k];order[k]=order[k-1];order[k-1]=t;}
 for(int j=0;j<n;j++){
  int id=order[j];
  if(!id)combatant(bx(a->x),by(a->y));
  else if(id==1)drawOpponent(i);
  else if(id<4){
   int x=bx(coverX(id-2)),y=by(coverY(id-2));
   oval(x-6,y+5,58,22,0x130912,138);
   // When a column passes in front of an actor, fade it without moving its collider.
   int fadeObject=0;
   for(int r=0;r<n;r++)if(r!=2&&r!=3){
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
  if(a->burst>0){glow(x,y,182,0x44fac4,117*(1-t));ellipseStroke(x,y,280*t,MINT,4);}
  for(int j=0;j<23;j++){
   float e=j*2.4,r=t*(41+112*rng(j*5+9));
   int u=x+r*cosf(e),v=y+r*sinf(e);
   line(u,v,x+(r*.64)*cosf(e),y+(r*.64)*sinf(e),j%3?GOLD:MILK,2+j%3);
  }
 }
 each(j,a->calls)if(a->calls[j].left>0){
  Cry c=a->calls[j];if(!c.n)continue;
  char s[20];snprintf(s,sizeof s,"-%d",c.n);
  int x=clamp(bx(c.x)+(j%2?38:-38),55,W-55),y=hi(77,by(c.y)-82-75*(.75-c.left));
  title(1,x,y,s,c.color);
 }
 trialHUD(i);
}
