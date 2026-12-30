// The LPC idle, walk and cut strips have the same registration point.
static void restingSprite(Img atlas,int x,int y,int row,int role,U hurt){
 // One screen pixel at the shoulder on a held breath. At this scale
 // a walk cell would move the grip and both feet sideways.
 float t=fmodf(clockgame+.71f*role,4.4f+.23f*(role%6));
 int inhale=t>1.36f&&t<2.88f;
 sprite(atlas,x-64,y-122-inhale,128,72+inhale,0,row*64,64,36,0,hurt);
 sprite(atlas,x-64,y-50,128,56,0,row*64+36,64,28,0,hurt);
}
static int suitRow(){
 int coat=fitted(COAT);
 return (coat==HIDE?1:coat==MAIL?2:coat==PLATE?3:0)+(fitted(CLOAK)?4:0);
}
static void dressed(int x,int y,int d,int index,int hurt){
 if(rw==256)sprite(mantle,x-64,y-122,128,128,index*128,(4*suitRow()+d)*128,128,128,0,hurt?0xffdfbc:0);
 else if(!index&&rw>=576)restingSprite(garb,x,y,4*suitRow()+d,0,hurt?0xffdfbc:0);
 else sprite(garb,x-64,y-122,128,128,index*64,(4*suitRow()+d)*64,64,64,0,hurt?0xffdfbc:0);
}
static int gripHeight(int held){
 return held==7?88:held==43?88:held==45?80:held==42||held==46||held==61?51:65;
}
static int gripPoint(int held,int h){
 return held==7?53:held==42||held==60||held==61?h*69/100:h*79/100;
}
// The glove leads the arc. Sample from the fitted grip sprite at the
// current wrist angle, then submit to the same depth pass as the actor.
static void sweep(int held,int x,int y,int d,int frame,int front){
 typedef struct {int x,y,angle,inFront;} Wrist;
 static const Wrist cuts[4][6]={
  {{-19,-39,-84,0},{-16,-46,-58,0},{-9,-56,-22,0},{9,-59,18,0},{32,-59,59,0},{42,-50,97,0}},
  {{11,-41,29,0},{-22,-24,-3,1},{-23,-30,-41,1},{-33,-34,-79,1},{-44,-54,-114,1},{-36,-56,-144,1}},
  {{-24,-26,-140,1},{-16,-30,-124,1},{-4,-26,-174,1},{17,-28,137,1},{38,-37,96,1},{42,-42,58,1}},
  {{-1,-40,-35,0},{20,-26,4,1},{23,-30,44,1},{32,-35,82,1},{39,-56,116,1},{34,-58,146,1}}
 };
 Wrist p=cuts[d][frame];
 if(front!=p.inFront)return;
 Img a=mounts[held];int h=gripHeight(held),pivot=gripPoint(held,h);
 float rad=p.angle*PI/180,co=cosf(rad),si=sinf(rad),scale=a.h/(float)h;
 int line=pivot*a.h/h,l=a.w,r=-1;
 for(int i=0;i<a.w;i++)if(a.p[line*a.w+i]>>24){if(i<l)l=i;r=i;}
 float u0=r<0?a.w/2.f:(l+r+1)*.5f;
 enum {R=80};
 U pixels[4*R*R]={0};
 // Expose the actual weapon texture over the preceding wrist motion.
 // Use the shortest signed angle, including the south-facing wrap.
 if(rw==256&&frame>0){
  Wrist prev=cuts[d][frame-1];int turn=(prev.angle-p.angle+540)%360-180;
  for(int k=1;k<=18;k++){
   float t=k*.047f,angle=rad+turn*PI/180*t,c=cosf(angle),s=sinf(angle);
   for(int v=0;v<h;v++){
    int width=(int)ceilf(a.w/scale);
    for(int u=0;u<width;u++){
     U ink=a.p[(int)(v*scale)*a.w+(int)(u*scale)];
     if(!(ink>>24))continue;
     float dx=u-u0/scale,dy=v-pivot;
     int xx=roundf(R+dx*c-dy*s+(prev.x-p.x)*t);
     int yy=roundf(R+dx*s+dy*c+(prev.y-p.y)*t);
     if((unsigned)xx>=2*R||(unsigned)yy>=2*R)continue;
     U *px=pixels+yy*2*R+xx;
     U wt=lo(112,(*px>>24)+(int)(17*(1-t)));
     *px=(wt<<24)|(ink&0xffffff);
    }
   }
  }
 }
 for(int j=-R;j<R;j++)for(int i=-R;i<R;i++){
  int u=floorf(u0+(i*co+j*si)*scale),v=floorf((pivot+j*co-i*si)*scale);
  if((unsigned)u<a.w&&(unsigned)v<a.h&&(abs(i)>2||abs(j)>2)&&(a.p[v*a.w+u]>>24))
    pixels[(j+R)*2*R+i+R]=a.p[v*a.w+u];
 }
 Img m={0};m.p=pixels;m.w=m.h=2*R;
 sprite(m,x+p.x-R,y+p.y-R,2*R,2*R,0,0,2*R,2*R,0,0);
}
