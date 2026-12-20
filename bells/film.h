typedef struct {float x,y,z,nx,ny,nz,u,v;} V;
typedef struct {float x,y,iz,u,v,r,g,b;} P;
typedef struct {int model,part,tx,n,m;V v[];} Chunk;
static float depth[H*W];
static P points[65536];
static inline U sampletex(Img im,float x,float y){
 int u=(int)x,v=(int)y,n=v*im.w+u;U*t=im.p+n;
 int fx=(x-u)*256,fy=(y-v)*256;
 return mix(mix(t[0],t[1],fx),mix(t[im.w],t[im.w+1],fx),fy);
}
static void raster(P a,P b,P c,Img im){
 float ux=b.x-a.x,uy=b.y-a.y,vx=c.x-a.x,vy=c.y-a.y;
 float det=ux*vy-uy*vx;if(fabsf(det)<.0001)return;
 int xmin=hi(0,ceilf(lo(a.x,lo(b.x,c.x)))),xmax=lo(W-1,hi(a.x,hi(b.x,c.x)));
 int ymin=hi(0,ceilf(lo(a.y,lo(b.y,c.y)))),ymax=lo(H-1,hi(a.y,hi(b.y,c.y)));
 if(xmax<xmin||ymax<ymin)return;
 float ds=vy/det,dt=-uy/det;
 for(int y=ymin;y<=ymax;y++){
 float s=(xmin-a.x)*ds-(y-a.y)*(vx/det),t=(xmin-a.x)*dt+(y-a.y)*(ux/det);
 for(int x=xmin;x<=xmax;x++,s+=ds,t+=dt){
 float f=1-s-t;if(s<-.00006||t<-.00006||f<-.00006)continue;
 float w=f*a.iz+s*b.iz+t*c.iz;int i=y*W+x;if(depth[i]>=w)continue;
 depth[i]=w;float q=1/w;
 float u=(a.u*f+b.u*s+c.u*t)*q,v=(a.v*f+b.v*s+c.v*t)*q;
 u-=floorf(u);v-=floorf(v);
 U k=sampletex(im,u*(im.w-1.01f),v*(im.h-1.01f));
 pix[i]=tint(k,a.r*f+b.r*s+c.r*t,a.g*f+b.g*s+c.g*t,a.b*f+b.b*s+c.b*t);
 }}}
static void model(int id,int part,float X,float Y,float zoom,float yaw,float pitch,float roll,float angle){
 const float ox[]={0,0,0,-.044,.4},oy[]={.84,0,.09,1.43,.43};
 float cy=cosf(yaw),sy=sinf(yaw),cx=cosf(pitch),sx=sinf(pitch),cz=cosf(roll),sz=sinf(roll);
 for(Chunk*m=(Chunk*)get("relics.bin")->data;m->model>=0;){
 int*index=(int*)(m->v+m->n);
 if(m->model==id&&(part==-1||part==m->part)){
 float e=id==3?(m->part==1?angle:m->part==2?-angle:0):0,pe=m->part==1?.93f:-.94f;
 float cs=cosf(e),sn=sinf(e);float flick=1+.07*sinf(now*15)+.04*sinf(now*22);
 for(int i=0;i<m->n;i++){
 V v=m->v[i];P*p=points+i;
 float x=v.x-ox[id],y=v.y-oy[id],z=v.z;
 if(id==4&&m->tx==6){y+=.002f*sinf(now*16+x*21);x+=.002f*sinf(now*18+y*20);}
 float px=pe+(x-pe)*cs+z*sn,pz=z*cs-(x-pe)*sn;
 float h=px*cy+pz*sy,k=pz*cy-px*sy;
 float j=y*cx-k*sx,l=k*cx+y*sx;
 float a=h*cz-j*sz,b=h*sz+j*cz;
 float iw=1/hi(.3,1-l*zoom/1230.f);
 p->x=X+a*zoom*iw;p->y=Y-b*zoom*iw;p->iz=iw;
 p->u=v.u*iw;p->v=v.v*iw;
 float nx=v.nx*cs+v.nz*sn,nz=v.nz*cs-v.nx*sn;
 float r=nx*cy+nz*sy,t=nz*cy-nx*sy;
 float g=v.ny*cx-t*sx,blue=t*cx+v.ny*sx;
 float red=r*cz-g*sz,green=r*sz+g*cz;
 float front=hi(0,.63*blue+.56*green-.53*red);
 float amber=hi(0,.86*red+.24*blue-.29*green)*flick;
 float spec=hi(0,.891*blue+.324*green-.31*red);spec*=spec;spec*=spec;spec*=spec;spec*=spec;
 float rim=1-fabsf(blue);rim*=rim;
 float powr=id==0?.4:id==3?.18:1.05;
 p->r=.33f+front*.92f+amber*1.22f+powr*spec+rim*.28f;
 p->g=.33f+front*1.02f+amber*.77f+powr*spec+rim*.29f;
 p->b=.39f+front*1.11f+amber*.31f+powr*spec+rim*.32f;
 if(m->tx==6){p->r=4;p->g=4;p->b=2;}
 }
 for(int i=0;i<m->m*3;i+=3)raster(points[index[i]],points[index[i+1]],points[index[i+2]],tex[m->tx]);
 }
 m=(Chunk*)(index+m->m*3);
 }}
static void backdrop(int i,float z,float dx,float dy){
 Img a=bg[i];float s=a.w/(W*z);
 for(int y=0;y<H;y++){
 float v=clamp(a.h*.5f+(y-H*.5f+dy)*s,0,a.h-1.1f);
 float u=a.w*.5f+(dx-W*.5f)*s;
 for(int x=0;x<W;x++,u+=s)pix[y*W+x]=sampletex(a,clamp(u,0,a.w-1.1f),v);
 }}
static void shot(int i,float sec){
 float p=1-expf(-sec*.15f);
 float a=sinf(sec*.23f),flick=1+.07f*sinf(now*13)+.041f*sinf(now*23);
 backdrop(i,1.12f+.09f*p,25*a,i==6?18:18-p*44);
 memset(depth,0,sizeof depth);
 if(i==2||i==10){
 float d=i==2?smooth((sec-.65)/3.4f):1-smooth(sec/3.5f);
 box(0,0,W,H,0x380b07,60+105*d);
 glow(575,245,384,0xff6417,180*d*flick);
 model(3,-1,576,250,367+44*p,0,-.07,0,1.15f*d);
 glow(575,254,440,i==10?0xffdf98:0xff3205,58*d*flick);
 if(i==10)glow(576,247,603,0xffe8ad,400*expf(-sq((sec-3.5)*2.3f)));
 }
 if(i==5){
 box(0,0,W,H,0x120c13,173);
 model(4,0,620-90*p,361+22*p,620+p*80,.18+.55*p,.11,0,0);
 for(int k=0;k<W*480;k+=3)if(depth[k]&&(pix[k]>>16&255)>240&&(pix[k]>>8&255)>141&&k/W<197&&k%W>406&&k%W<763){
 if(k%52==0)glow(k%W,k/W,57,0xff7b24,16*flick);}
 glow(570,158,318,0xff891f,40*flick);
 }
 if(i==6){
 model(0,0,617-95*p,332+p*84,365+p*80,-.95f+.38f*p,-.17,0,0);
 glow(475-156*p,70,359,0xffe5a4,82);
 }
 if(i==7){
 box(0,0,W,H,0x1a0e15,99);
 float fall=lo(1,sq(sec/1.58));
 model(1,-1,430+205*fall,72+379*fall-23*fabsf(sinf(lo(1,hi(0,sec-1.58)*2.7)*PI)),436-35*fall,-.28f+p*.57f,.06+.63*fall,.2+1.08*fall,0);
 glow(805,390,357,0xff6117,92*flick);
 }
 if(i==9){
 box(0,0,W,H,0x08142d,92);
 glow(576,268,339,0x639fd2,67);
 model(2,0,576,260+16*a,1118+p*116,sec*.52,.1,3.54-.52*p,0);
 glow(576,199,218,0xffda77,48+25*a);
 }
 if(i==3)glow(164,418,479,0xff3904,145*flick);
 if(i==0||i==1||i==11)glow(610,146,305,0xffd186,32);
 int fire=i==2||i==3||i==7||i==10;
 dust(fire?163:58,fire,fire?1.61:.49,0,0);
}

