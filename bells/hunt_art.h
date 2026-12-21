static void beastArt(int i,int x,int y,int size,float t,float rad,int moving,float gait,float wind,float fx,int hurt){
 int face=direction(cosf(rad),sinf(rad));
 int f=i==0?(int[]){0,1,2,1}[(int)(t*11)%4]:moving?((int)gait%4):(int[]){0,1,2,3,2,1}[(int)(t*5)%6];
 if(i&&wind>0)f=4;
 if(i&&fx>0)f=i==1?7+((int)clamp((.34-fx)*9,0,2)):5;
 int u=x-size/2,v=y-size*116/128;
 for(int j=0;j<4;j++)
  sprite(fiends,u+(j==0?-2:j==1?2:0),v+(j==2?-2:j==3?2:0),size,size,128*f,(4*i+face)*128,128,128,0,0x170e15);
 sprite(fiends,u,v,size,size,128*f,(4*i+face)*128,128,128,0,hurt?0xffdec1:0);
}
// Flare facings run W, NW, N, NE, E, SE, S, SW. Gameplay and atlas share a foot pivot.
static int clipFrame(float gait,int moving,float wind,float span,float release,float dead,float idle){
 if(dead>0)return 18+(int)clamp(8*(1-dead/.88f),0,7);
 if(wind>0)return 12+(int)clamp(3.9*(1-wind/span),0,3);
 if(release>0)return 16+(release<.13);
 if(moving)return 4+((int)gait&7);
 return (int[]){0,1,2,3,2,1}[(int)(idle*6)%6];
}
static void hunter(int art,int x,int y,int size,int frame,float rad,int hurt){
 int row=((int)roundf(rad*4/PI)+4)&7;
 sprite(hunters[art],x-size/2,y-size*103/144,size,size,144*frame,144*row,144,144,0,hurt?0xffdbc0:0);
}
static void patrolArt(int i,int pass){
 int n=patrolCount(i),idx[18];
 int closest=-1;float best=220;
 for(int k=0;k<n;k++)if(scouts[k].hp){
  float d=dist(scouts[k].x,scouts[k].y,g.x,g.y);
  if(d<best&&clearShot(g.x,g.y,scouts[k].x,scouts[k].y)){best=d;closest=k;}
 }
 for(int j=0;j<n;j++){
  idx[j]=j;
  for(int k=j;k>0&&scouts[idx[k-1]].y>scouts[idx[k]].y;k--){
   int a=idx[k-1];idx[k-1]=idx[k];idx[k]=a;
  }
 }
 for(int b=0;b<n;b++){
  int j=idx[b];Scout *p=scouts+j;
  if((p->y>g.y)!=pass||(!p->hp&&p->dead<=0))continue;
  int x=X(p->x),y=Y(p->y);
  if(x< -99||x>rw+99||y< -40||y>rh+166)continue;
  if(dist(g.x,g.y,p->x,p->y)>95&&!clearShot(g.x,g.y,p->x,p->y))continue;
  int size=(int[]){223,238,193,242,218,218}[p->art];
  oval(x,y,37,12,0x120b15,147);
  if(p->wind>0){
   float q=1-p->wind/p->span;
   int u=X(p->u),v=Y(p->v);
   for(int k=0;k<48;k++)diamond(u+64*cosf(k*PI/24),v+37*sinf(k*PI/24),2,0xe08053);
   if(p->art>=4){float f=smooth((q-.55)/.45);glow(x+(u-x)*f,y-66+(v-y+66)*f,27,0xff8041,208);}
  }
  foot=p->y;
  int f=clipFrame(p->gait,p->moving,p->wind,p->span,p->release,p->dead,clockgame+j);
  hunter(p->art,x,y,size,f,p->angle,p->hurt>.17);
  foot=0;
  if(!p->hp&&p->dead>.09){
   int v=y-65-46*(.88-p->dead);
   char msg[16];sprintf(msg,"+%d",2+i/2);
   icon(6,x-15,v,28);title(0,x+15,v,msg,GOLD);
  }
  if(j==closest&&p->hp&&(p->memory>0||p->hp<p->max||p->wind>0)){
   char s[48];sprintf(s,"%s   Lv %d",species[p->art],levelAt(i)-1);
   int v=y-117,w=len(0,s)+17;
   box(x-w/2,v-12,w,26,0x120a10,215);center(0,x,v,s,CREAM);
   rect(x-w/2,v+13,w,5,INK);rect(x-w/2,v+13,w*p->hp/p->max,4,0xf1603b);
  }
 }
 if(!pass&&arrowMark>=0&&shooting&&blade>.2){
  float q=(.39-blade)/.19;int x=X(g.x),y=Y(g.y)-50;
  int dx=X(scouts[arrowMark].x)-x,dy=Y(scouts[arrowMark].y)-49-y;
  line(x+dx*q,y+dy*q,x+dx*(q-.13),y+dy*(q-.13),GOLD,3);
 }
 if(!pass)for(int k=0;k<2;k++){
  int x=X(stores[i][k][0]),y=Y(stores[i][k][1]);
  if(!(g.coffers>>(2*i+k)&1)&&x>0&&y>0&&x<rw&&y<rh){glow(x,y-32,89,GOLD,63);sparkle(x,y-66,6,GOLD);}
 }
}
