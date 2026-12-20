// Skeleton, UV-mapped skinned meshes and shared pixel framebuffer.
typedef struct{float x,y,z;} Vec;
static inline Vec vec(float x,float y,float z){return(Vec){x,y,z};}
static inline Vec plus(Vec a,Vec b){return vec(a.x+b.x,a.y+b.y,a.z+b.z);}
static inline Vec minus(Vec a,Vec b){return vec(a.x-b.x,a.y-b.y,a.z-b.z);}
static inline Vec times(Vec a,float s){return vec(a.x*s,a.y*s,a.z*s);}
static inline float dp(Vec a,Vec b){return a.x*b.x+a.y*b.y+a.z*b.z;}
static inline Vec blend(Vec a,Vec b,float k){return plus(a,times(minus(b,a),k));}
typedef struct{Vec x,y,z,p;} Mat;
static inline Vec rot(Mat a,Vec p){return plus(plus(times(a.x,p.x),times(a.y,p.y)),times(a.z,p.z));}
static inline Vec pt(Mat a,Vec p){return plus(a.p,rot(a,p));}
static Mat mul(Mat a,Mat b){return(Mat){rot(a,b.x),rot(a,b.y),rot(a,b.z),pt(a,b.p)};}
static Mat angle(float a,float b,float c){
 float x=cosf(a),s=sinf(a),y=cosf(b),t=sinf(b),z=cosf(c),u=sinf(c);
 return(Mat){{y*z+t*s*u,x*u,-t*z+y*s*u},{-y*u+t*s*z,x*z,t*u+y*s*z},{t*x,-s,y*x},{0,0,0}};
}
static Mat matrix(Vec org,float a,float b,float c,float k){
 Mat m=angle(a,b,c);m.p=org;m.x=times(m.x,k);m.y=times(m.y,k);m.z=times(m.z,k);return m;}
static Mat pivot(Vec p,float a,float b,float c){
 Mat m=angle(a,b,c);m.p=minus(p,rot(m,p));return m;}
typedef struct{int16_t xyz[3];uint16_t uv[2];int8_t n[3];byte b,j,w;int8_t eyelid[3];byte pad;} Skin;
typedef struct{int id,mat,tex,col,n,m;Skin vertices[];} Surface;
typedef struct{float x,y,d,u,v,shade,spec,edge;} Corner;
#define RW 384
#define RH 216
static Corner vs[65536];
static U frame[RW*RH];static float zbuf[RW*RH];
static Img mats[100];
static Surface *meshes[64][16];static int parts[64],pw,ph;
static Vec bones[64][13],focus;static float fov,cdist,lightSign=1;
static Mat viewM;static int style,portraitView;
extern char *stbi_zlib_decode_malloc(char*,int,int*);
static void preload(){
 int n;Asset*f=get("cast.bin");int *a=(int*)stbi_zlib_decode_malloc((char*)f->data,f->size,&n);
 if(!a)exit(8);
 memcpy(bones,a+2,sizeof bones);
 Surface*m=(Surface*)((byte*)(a+2)+sizeof bones);
 for(int j=0;j<a[1];j++){
 meshes[m->id][parts[m->id]++]=m;
 m=(Surface*)((byte*)(m->vertices+m->n)+((6*m->m+3)&~3));}
 for(int j=0;j<a[0];j++){char buf[25];sprintf(buf,"ma%d.tex",j);mats[j]=load(buf);}
}
static void camera(int w,int h,Vec target,float yaw,float pitch,float d,float lens,int st){
 pw=w;ph=h;memset(zbuf,0,w*h*sizeof(float));focus=target;viewM=angle(pitch,0,0);viewM=mul(viewM,angle(0,yaw,0));cdist=d;fov=lens;style=st;lightSign=1;portraitView=0;}
static inline Vec cam(Vec p){return rot(viewM,minus(p,focus));}
static inline Vec proj(Vec p){
 float iz=1.f/(cdist-p.z);
 return vec(pw*.5f+p.x*fov*iz,ph*.5f-p.y*fov*iz,iz);}
static inline void tri3(Corner a,Corner b,Corner c,Img tx,int type,Vec dye){
 if(a.d<=0||b.d<=0||c.d<=0)return;
 float ax=b.x-a.x,ay=b.y-a.y,bx=c.x-a.x,by=c.y-a.y,det=ax*by-ay*bx;
 if(fabsf(det)<.008)return;
 int x0=hi(0,ceilf(lo(a.x,lo(b.x,c.x)))),x1=lo(pw-1,hi(a.x,hi(b.x,c.x)));
 int y0=hi(0,ceilf(lo(a.y,lo(b.y,c.y)))),y1=lo(ph-1,hi(a.y,hi(b.y,c.y)));
 if(x1<x0||y1<y0)return;
 float ds=by/det,dt=-ay/det,uu=-bx/det,vv=ax/det;
 for(int y=y0;y<=y1;y++){
 float s=(x0-a.x)*ds+(y-a.y)*uu,t=(x0-a.x)*dt+(y-a.y)*vv;
 for(int x=x0;x<=x1;x++,s+=ds,t+=dt){
 float k=1-s-t;if(s<-.0003||t<-.0003||k<-.0003)continue;
 float z=k*a.d+s*b.d+t*c.d;int j=x+pw*y;if(z<=zbuf[j])continue;
 float u=(a.u*k+b.u*s+c.u*t)/z,v=(a.v*k+b.v*s+c.v*t)/z;
 U src=tx.p[(int)clamp(u,0,tx.w-1)+(int)clamp(v,0,tx.h-1)*tx.w];if((src>>24)<86)continue;
 float r=src>>16&255,g=src>>8&255,l=src&255,lum=(r+2*g+l)*.25f;
 float li=a.shade*k+b.shade*s+c.shade*t,spec=a.spec*k+b.spec*s+c.spec*t,rim=a.edge*k+b.edge*s+c.edge*t;
 if(type==3||type==4||type==5||type==6||type==8){
 float q=type==3?.46+lum*.005:type==4?.31+lum*.005:type==5?.59+lum*.006:type==6?.53+lum*.0045:.34+lum*.004;
 r=dye.x*q;g=dye.y*q;l=dye.z*q;}
 if(type==1){r*=dye.x*.00449;g*=dye.y*.00434;l*=dye.z*.00439;}
 if(type>0){
   float ramp=li<.52?.47:li<.71?.65:li<.89?.84:li<1.055?1:1.115;
   li=ramp*.79+li*.21;
   if(type==6){li*=.90;spec=spec>76?52:spec>49?21:spec*.11;}
   else if(type!=2) spec=spec>75?32:spec*.12;
   if(type==3||type==5)spec=spec>19?56:spec;
   if(type==3)rim*=.47;
   if(type==1){r=(r+16)*.98;g+=8;l+=5;}
 }
 if(type==2){li=.98;spec=0;float eye=lo(sq(u/tx.w-.707)+sq(v/tx.h-.293),sq(u/tx.w-.293)+sq(v/tx.h-.707));if(eye<.03){r=28;g=48;l=52;}if(eye<.013){r=13;g=10;l=18;}}
 if(type==0){r*=.87;g*=.87;l*=.89;}
 float hot=style==1?1:style==2?.6:style==3?.05:.32;
 float edge=rim*(type==6?91:type==1?30:48);
 float gold=spec*(type==6?1.8:type==3?.45:type==1?.38:.19);
 float day=style==3?.76:1;
 float R=r*li*(.93+hot*.46)*day+edge+gold+6;
 float G=g*li*(.99-hot*.22)+edge*(.94-.42*hot)+gold*.93+6;
 float B=l*li*(1.08-hot*.42)+edge*(1.1-.82*hot)+gold*.85+13;
 if(type>0){
   float shade=clamp((1-li)*1.73,0,1);
   R=R*(1-.11*shade)+3;G=G*(1-.06*shade);B+=shade*14;
   if(type==3){R+=.19*gold;G+=.095*gold;}
 }
 if(!portraitView){
 float mist=clamp((1/z-cdist+1.5f)*.038,0,.88);
 R=R*(1-mist)+(style==1?180:style==3?86:157)*mist;
 G=G*(1-mist)+(style==1?61:style==3?103:154)*mist;
 B=B*(1-mist)+(style==1?41:style==3?147:156)*mist;}
 frame[j]=rgb(R,G,B);zbuf[j]=z;
 }}}
static void renderModel(int id,Mat world,Mat *rig,float blink){
 Vec ctr=cam(world.p);Mat m=mul(viewM,world);
 m.p=ctr;
 float inv=1.f/sqrtf(dp(m.x,m.x));
 for(int ii=0;ii<parts[id];ii++){
 Surface *s=meshes[id][ii];Img tx=mats[s->tex];int mat=s->mat;
 if(portraitView==1&&(s->tex==7||s->tex==8))continue;
 if(portraitView==2&&mat==2)continue;
 Vec dye=vec(s->col>>16&255,s->col>>8&255,s->col&255);
 for(int j=0;j<s->n;j++){
 Skin v=s->vertices[j];Vec p=vec(v.xyz[0]/1500.f,v.xyz[1]/1500.f,v.xyz[2]/1500.f),n=vec(v.n[0]*.007874f,v.n[1]*.007874f,v.n[2]*.007874f);
 if(rig){
 if(id==27&&s->tex==46){p.x*=1.19;p.z-=.47;p.y+=.12;}
 if(blink>0&&mat==1)p=plus(p,times(vec(v.eyelid[0],v.eyelid[1],v.eyelid[2]),blink/385));
 if(mat==8){float a=.32*sinf(now*3.4);p.z-=fabsf(p.x)*(.27+a);p.y+=fabsf(p.x)*(.31-a*.5);}
 Mat A=rig[v.b];
 if(v.w){Mat B=rig[v.j];float f=v.w/255.f;p=blend(pt(A,p),pt(B,p),f);n=blend(rot(A,n),rot(B,n),f);}
 else{p=pt(A,p);n=rot(A,n);}
 }
 if(rig&&portraitView==2){
  // Larger heads and shoulders give the small world actors a legible silhouette.
  float head=clamp((p.y-bones[id][1].y+1.30)*1.03,0,1);
  p.x*=1.12+.335*head;
  p.z=(p.z-.35)*(1+.34*head)+.35;
  p.y=p.y*.895f+head*(p.y-bones[id][1].y+.9)*.46;
 }
 Vec pos=pt(m,p),h=proj(pos);n=times(rot(m,n),inv);
 if(n.z<0)n=times(n,-1);
 float light=clamp(n.y*.49+n.x*lightSign*.64+n.z*.55,0,1);
 float spec=hi(0,n.y*.25+n.x*lightSign*.35+n.z*.898);
 spec*=spec;spec*=spec;spec*=spec;spec*=spec;
 float rim=hi(0,.14f-n.x*lightSign*.91f+n.y*.4f-n.z*.43f);
 float value=.4f+.75f*light;
 if(mat==1||mat==4||mat==5||mat==6)value=.385+.79*light;
 if(mat==1)value*=.97+.11*n.y;
 vs[j]=(Corner){h.x,h.y,h.z,v.uv[0]/65535.f*(tx.w-1)*h.z,(1-v.uv[1]/65535.f)*(tx.h-1)*h.z,value,92.f*spec,rim*rim};}
 uint16_t*ix=(uint16_t*)(s->vertices+s->n);
 for(int i=0;i<s->m;i++,ix+=3)tri3(vs[ix[0]],vs[ix[1]],vs[ix[2]],tx,mat,dye);
 }}
enum {STILL,PACE,STRIKE,BESEECH,FALLEN,RAISE,DEFEND,SPEAK,COMMAND};
static void object3(int id,float x,float y,float z,float scale,float yaw){renderModel(id,matrix(vec(x,y,z),0,yaw,0,scale),NULL,0);}
static void actor3(int id,Vec pos,float scale,float yaw,int action,float motion,float nod,float turn,int weapon){
 Vec *j=bones[id];Mat r[13];float q=now*2.54+id*.9,b=.015*sinf(q),leg=0,back=0,lean=0;
 float sa=.58,sb=-.58,la=-.015,ra=-.015,le=-.77,re=-.77,rotbody=0,armYaw=0,bladeRot=0;
 float blink=hi(0,1-fabsf(fmodf(now+.52*id,3.47f)-1.9f)*11);
 if(action==PACE){leg=.505*sinf(motion);la-=leg*.72;ra+=leg*.72;le+=.14;re+=.14;back=.055;pos.y+=scale*.039*fabsf(cosf(motion));rotbody=-.14*leg;}
 if(action==STRIKE){float d=smooth((motion-.23)*2.4);
  ra=.25+1.24*smooth(motion*4)-1.41*d;re=-.24+.33*sinf(motion*PI);sb=-.48+.23*d;
  armYaw=-.86+1.82*d;rotbody=.67-1.26*d;la=.34;le=-.25;back=.19*d;leg=.4;bladeRot=.6-1.62*d;}
 if(action==DEFEND){ra=.35;re=.06;le=.04;la=.45;sb=-.42;leg=.23;rotbody=.33;bladeRot=.68;}
 if(action==COMMAND){ra=.94;sb=-.29;re=-.65;rotbody=-.19;}
 if(action==BESEECH){sa=.98;sb=-.98;le=re=.77;ra=la=.37;nod=-.19;back=.18;}
 if(action==RAISE){ra=la=1.58+.49*motion;le=re=-.57;sa=.18;sb=-.18;nod=-.26;rotbody=.16;bladeRot=.75;}
 if(action==FALLEN){float collapse=page==9?motion:1;back=-1.545*collapse;pos.y+=.18*scale*collapse;lean=.025;blink=1;sa=.24;sb=-.34;leg=.12;la=-.06;ra=.17;}
 if(action==SPEAK){ra=.12+.12*sinf(q*1.2);re=-.49;rotbody=.035*sinf(q*.56);}
 float mouth=action==SPEAK?.056f*(1+.63*sinf(now*17)+.31*sinf(now*26)):action==COMMAND?.135f:0;
 r[0]=pivot(j[0],b,rotbody,0);
 r[1]=mul(r[0],pivot(j[1],nod+b*1.9,turn,.02*sinf(q*.7)));
 r[2]=mul(r[1],pivot(plus(j[2],vec(0,.11,-.75)),mouth,0,0));
 r[3]=mul(r[0],pivot(j[3],-la,0,-sa));
 r[4]=mul(r[3],pivot(j[4],-le,-.32,.04));
 r[5]=mul(r[0],pivot(j[5],-ra,armYaw,-sb));
 r[6]=mul(r[5],pivot(j[6],-re,.3,-.04));
 r[7]=pivot(j[7],-leg,0,-.07);
 r[8]=mul(r[7],pivot(j[8],hi(0,-leg)*.55,0,0));
 r[9]=pivot(j[9],leg,0,.07);r[10]=mul(r[9],pivot(j[10],hi(0,leg)*.55,0,0));
 Mat root=matrix(pos,back,yaw,lean,scale*.1f);
 renderModel(id,root,r,blink);
 if(weapon&&portraitView!=1){
 Vec phand=pt(r[6],plus(j[12],vec(-.16,-.1,.46)));if(portraitView==2){phand.x*=1.12;phand.y*=.895;}Vec hand=pt(root,phand);
 Mat held=matrix(hand,action==RAISE?-.17:action==STRIKE?-bladeRot+.37:action==DEFEND?.23:.14,yaw+rotbody+armYaw,.13,scale*(weapon==2?.76:.56));
 renderModel(weapon==2?32:30,held,NULL,0);
 if(weapon==1&&portraitView!=2){Vec grip=pt(root,pt(r[4],plus(j[11],vec(.23,0,.39))));renderModel(31,matrix(grip,0,yaw+.37,-.1,.59*scale),NULL,0);}
 }}
static U pigment(U a){
 int r=(a>>16&255),g=(a>>8&255),b=(a&255);
 return rgb((r+5)/11*11,(g+5)/10*10,(b+6)/12*12);}
static void composite(int x0,int y0,int scale,int full,int ink){
 for(int y=0;y<ph;y++)for(int x=0;x<pw;x++){
 int j=y*pw+x;float z=zbuf[j];U c=frame[j];
 if(!z&&!full)continue;
 if(ink&&z&&x>0&&x<pw-1&&y>0&&y<ph-1){
 float v=lo(lo(zbuf[j-1],zbuf[j+1]),lo(zbuf[j-pw],zbuf[j+pw]));
 if(!v||v<z*.91)c=mix(c,0x29172c,ink);}
 c=pigment(c);
 int col=x0+x*scale,row=y0+y*scale;
 if(col>=W||row>=H||col<=-scale||row<=-scale)continue;
 for(int b=0;b<scale;b++)if((unsigned)(row+b)<H)for(int a=0;a<scale;a++)if((unsigned)(col+a)<W)pix[(row+b)*W+col+a]=c;
 }}
static void closeup(int id,int right,int active){
 float dir=right?-1:1;
 float t=now*1.61+id;
 float y=bones[id][1].y*.1-.048;
 camera(160,164,vec(.014*dir,y,.055),0,0,1.51,active?421:403,0);
 portraitView=1;lightSign=dir;
 actor3(id,vec(0,0,0),1,dir*(.49+.035*sinf(t*.51)),active?SPEAK:STILL,0,.015+.043*cosf(t),dir*(.16+.087*sinf(t)),0);
 composite(right?W-397:-83,right?190:161,3,0,171);
}

