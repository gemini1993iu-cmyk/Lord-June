typedef struct{float x,y,z;} V;
typedef struct{V a,b,c;U k;} Face;
typedef struct{float x,y,d,u,v;} Pt;
static V sub(V a,V b){return (V){a.x-b.x,a.y-b.y,a.z-b.z};}
static V cross(V a,V b){return(V){a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
static float dep[W*H],cx,cy,rot,srot,tilt,stilt,zoom,open,pop;
static Pt project(V a,float u,float v){
 float x=a.x-cx,z=a.z;
 float dx=x*rot+z*srot,dz=z*rot-x*srot;
 float iz=1/(1080-a.y*stilt-dz*tilt);
 return(Pt){480+zoom*dx*iz,cy+zoom*(dz*stilt-a.y*tilt)*iz,iz,u*iz,v*iz};
}
static void tri(Pt a,Pt b,Pt c,U col,Img *tex,float tone){
 float ax=b.x-a.x,ay=b.y-a.y,bx=c.x-a.x,by=c.y-a.y;
 float den=ax*by-ay*bx;if(fabsf(den)<.004)return;
 int x0=hi(0,floorf(lo(a.x,lo(b.x,c.x)))),y0=hi(0,floorf(lo(a.y,lo(b.y,c.y))));
 int xm=lo(W-1,ceilf(hi(a.x,hi(b.x,c.x)))),ym=lo(H-1,ceilf(hi(a.y,hi(b.y,c.y))));
 float A=by/den,B=-ay/den,C=-bx/den,D=ax/den;
 for(int y=y0;y<=ym;y++){
 float p=(x0-a.x)*A+(y-a.y)*C,q=(x0-a.x)*B+(y-a.y)*D;
 for(int x=x0;x<=xm;x++,p+=A,q+=B){
 if(p<-.0001f||q<-.0001f||p+q>1.0001f)continue;
 float r=1-p-q,d=a.d*r+b.d*p+c.d*q;
 int i=x+y*W;if(d<=dep[i])continue;
 dep[i]=d;
 if(tex){
 float inv=1/d;
 int u=(a.u*r+b.u*p+c.u*q)*inv,v=(a.v*r+b.v*p+c.v*q)*inv;
 U k=tex->p[(int)clamp(v,0,tex->h-1)*tex->w+(int)clamp(u,0,tex->w-1)];
 pix[i]=tint(k,tone,tone,tone);
 }else pix[i]=col;
 }}}
static void flat(V a,V b,V c,U col){tri(project(a,0,0),project(b,0,0),project(c,0,0),col,NULL,1);}
static void quad(V a,V b,V c,V d,U col){flat(a,b,c,col);flat(c,d,a,col);}
static void leaf(float angle,float size,float base,Img *art,float bend,int reverse){
 Pt a,b;float f=cosf(angle),s=sinf(angle);
 for(int i=0;i<=32;i++){
 float t=i/32.f,k=size*t,h=bend*(sinf(t*PI)*.5+1-expf(-t*19));
 V u={k*f-h*s,base+k*s+h*f,-size*.61f},v=u;v.z=-v.z;
 Pt p=project(u,(reverse?1-t:t)*(art->w-1),0),q=project(v,(reverse?1-t:t)*(art->w-1),art->h-1);
 if(i){float light=.98f-.21f*s+.035f*sinf(t*PI);
 tri(a,b,p,0,art,light);tri(b,q,p,0,art,light);}
 a=p;b=q;
 }}
static void boards(int side){
 float edge=side*351,z=428/2.f;
 for(int j=-32;j<0;j++){
 float x=edge+(j<-24?side*9:0),y=j;
 U k=j<-24?(j==-31?0xb48146:0x5b1f2b):(j%4==0?0xad7042:j%3==0?0xcf9a5b:0xf5d794);
 float e=z+(j<-24?6:0);
 quad((V){0,y,e},(V){x,y,e},(V){x,y+1,e},(V){0,y+1,e},k);
 quad((V){x,y,-e},(V){x,y,e},(V){x,y+1,e},(V){x,y+1,-e},k);
 if(j==-25)quad((V){0,y,e},(V){x,y,e},(V){x,y,-e},(V){0,y,-e},0x752436);
 }
}
static V orient(V a,float x,float y,float z,float k,float f,float s,float h){
 return (V){x+k*(a.x*f+a.z*s),y+k*a.y*h,z+k*(a.z*f-a.x*s)};
}
static void model(char*name,float x,float z,float height,float dir,float rise,int style){
 Asset*m=get(name);Face *fs=(Face*)m->data;float f=cosf(dir),s=sinf(dir),h=smooth(pop-rise),y=9+rise*h;
 if(h<.01)return;
 for(int i=0;i<(int)(m->size/sizeof(Face));i++){
 Face g=fs[i];
 V a=orient(g.a,x,y,z,height,f,s,h),b=orient(g.b,x,y,z,height,f,s,h),c=orient(g.c,x,y,z,height,f,s,h);
 V n=cross(sub(b,a),sub(c,a));float l=sqrtf(n.x*n.x+n.y*n.y+n.z*n.z);
 if(!l)continue;
 float k=.79f+.49f*(-.51f*n.x+.78f*n.y+.36f*n.z)/l;
 U col=g.k;
 if(style==1)col=tint(col,1.44f,1.68f,1.54f);
 if(style==2)col=mix(tint(col,1.28f,.91f,1.13f),0x9e1637,36);
 if(style==3)col=mix(tint(col,1.45f,1.3f,1.04f),0xffedb0,40);
 if(style==4)col=mix(col,0x38334e,90);
 col=tint(col,k*1.05f,k,k*.98f);
 V sa={a.x+a.y*.27f,8.8f,a.z-a.y*.22f},sb={b.x+b.y*.27f,8.8f,b.z-b.y*.22f},sc={c.x+c.y*.27f,8.8f,c.z-c.y*.22f};
 flat(sa,sb,sc,0xaf7b4a);flat(a,b,c,col);
 }}
static void island(float x,float z,float w,float d,U color,float y){
 for(int i=0;i<40;i++){
 float u=i*PI/20,v=(i+1)*PI/20;
 V a={x+cosf(u)*w,y,z+sinf(u)*d},b={x+cosf(v)*w,y,z+sinf(v)*d},p=a,q=b;p.y=1;q.y=1;
 flat((V){x,y,z},a,b,color);quad(a,b,q,p,i%2?0x78522e:0x885931);
 }}
static void light3(float x,float y,float z,float r,U col,int a){
 Pt t=project((V){x,y,z},0,0);glow(t.x,t.y,r,col,a);
}
static void stage(int scene){
 if(pop<=0)return;
 int war=(scene==4||scene==2),demon=(scene==2||scene>=4);
 island(-137,6,158,116,war?0x8c6547:0x789442,8.45);
 island(136,14,157,124,demon?0x563348:0x8ca246,8.6);
 for(int j=0;j<5;j++)model("mountain2.mesh",-196+j*93,-96,76+(j%2)*29,.4+.61*j,.02*j,war?4:0);
 for(int j=0;j<13;j++){
 int x=(int[]){-263,-246,-212,-164,-55,68,238,219,194,-71,141,247,265}[j],z=(int[]){-3,43,69,-59,83,83,-38,15,83,-73,-65,38,-3}[j];
 if((demon&&x>0)||(war&&j%3==0))continue;
 model("ppt.mesh",x,z,44+(j*13)%51,j*.5,.01*j,1);
 }
 if(scene<=2){
 model("ppc.mesh",-111,0,121,-.16,.05f,0);
 model("cottage3.mesh",-136,86,43,.22,.16,0);
 }
 if(scene==1||scene==3){
 model("windmill1.mesh",144,-14,145,-.28,.08,0);
 model("cottage3.mesh",80,68,65,-.08,.16,0);
 model("cottage3.mesh",154,74,46,.22,.2,0);
 }
 if(demon){
 if(scene!=5){
 for(int j=0;j<5;j++)model("skeleton0.mesh",54+42*j,94-abs(j-2)*12,45,-.6,.02*j,4);
 model("ppd.mesh",202,-64,60,-.4,.13,2);
 }
 float sealProgress=scene==5?smooth((age-2.6)*.58):0;
 if(scene==5){
 island(121,19,81,68,0x8e242f,8.7);
 island(121,19,74,62,0x291a33,8.8);}
 if(sealProgress<.98f)model("d3.mesh",114,8,(scene==5?116:180)*(1-sealProgress),-.46+sealProgress,.12,2);
 if(sealProgress>.5f){
 for(int i=0;i<9;i++){float k=2*PI*i/9;
 Pt p=project((V){120+52*cosf(k),13,18+46*sinf(k)},0,0);sparkle(p.x,p.y,6+4*sinf(now*2+i),0xffde84);}
 }
 light3(129,47,41,140,0xff3310,59);
 }
 if(scene>=3){
 model("omnia.mesh",-106,26,168,.32,.12,3);
 light3(-106,133*smooth(pop),26,126,0xffdf6b,75);
 for(int j=0;j<7;j++){
 Pt t=project((V){-109+91*cosf(now*.65f+j*1.4f),65+fmodf(now*25+j*49,135),sin(j*3.f)*36},0,0);
 sparkle(t.x,t.y,3+j%6,0xfff9b6);}
 }
 if(scene==3)for(int j=0;j<3;j++)model("villager0.mesh",-27+j*38,93,50,-.8,.08*j,0);
 if(scene==4){
 for(int i=0;i<38;i++){float v=fmodf(23*i+now*43,99);
 Pt t=project((V){(i*137%394)-197+6*sinf(v*.109+i),9+v,i*29%107},0,0);
 if(i%4==0)glow(t.x,t.y,24,0xff5c16,50);
 diamond(t.x,t.y,i%3+1,0xffaf50);}
 }
 if(scene==5){
 float y=149+7*sinf(now*1.7);for(int i=0;i<8;i++){
 float a=i*PI*.25f+now,b=a+PI*.25f;
 V u={26+29*cosf(a),y,40+29*sinf(a)},v={26+29*cosf(b),y,40+29*sinf(b)};
 flat(u,v,(V){26,y+53,40},i%2?0xffbb29:0xfff398);flat(v,u,(V){26,y-53,40},i%2?0xfff4a9:0xff9234);}
 light3(26,y,40,127,0xffd253,153);
 }
}
static const char *chapter[]={"","The Mortal Realm","The Gate of Hell","A Child's Prayer","The Great War","The Force of Amina"};
static const char *story[][2]={
 {"",""},
 {"Once upon a time, the people of Melior sang as they worked.","From the hills to the sea, their song filled the mortal realm."},
 {"Far below, a demon heard them. His name was Hagaraga.","\"All this shall be mine!\" he cried, and led his host into Melior."},
 {"A little girl clasped her hands. Soon all Melior prayed with her.","\"O Omnia, our Goddess, bless us and keep us safe.\""},
 {"Omnia took up arms against Hagaraga and his dreadful host.","So fierce was their war that two thirds of the world lay in ruin."},
 {"At last, Omnia called forth the Force of Amina. With its light,","she sealed Hagaraga and all his army back in Hell."}};
static void book(){
 float t=smooth(turn);
 open=page>0?1:t;
 memcpy(pix,desk.p,sizeof pix);memset(dep,0,sizeof dep);
 int candles[][2]={{88,89},{144,27},{890,284},{83,350},{911,200}};
 each(i,candles){int x=candles[i][0],y=candles[i][1];
 float k=sin(now*6+i*8)+sin(now*13-i);glow(x,y,99+k*4,0xff8328,98);
 oval(x,y,7,10,0xff991d,250);line(x,y+5,x+k*3,y-17,0xffcd37,6);oval(x,y,4,9,0xfff2ab,255);}
 box(0,0,W,H,0x0e0c1b,40);
 cx=175*(1-open);cy=221+open*28;
 float angle=(1-open)*.09f+.065f*sinf(now*.43f)*open;
 rot=cosf(angle);srot=sinf(angle);angle=1.2f-open*.50f+.02f*sinf(now*.67f);
 tilt=cosf(angle);stilt=sinf(angle);zoom=1060+open*48;
 oval(487,327,288+139*open,168,0x120e18,145);
 boards(1);leaf(0,351,0,&sheet,5,0);
 if(open>0){boards(-1);leaf(PI,351,0,&sheet,-5,0);}
 if(!page)leaf(t*PI,358,10,t<.5?&cover:&sheet,0,0);
 else if(turn>0)leaf(t*PI,351,9,&sheet,14*sinf(t*PI),0);
 if(page){
 pop=turn>0?1-smooth(turn*3):clamp(age*1.6,0,1.2);
 stage(page);
 }
 for(int j=0;j<44;j++){
 int x=(int)(j*247.13+sin(now*.4+j)*32+96)%960,y=540-(int)(j*123.87+now*(10+j%6))%570;
 int w=(int)(2.4f+2.3f*sinf(j+now*1.4));if(w) sparkle(x,y,w,0xffdc81);}
 if(turn==0){
 if(!page){
 fog(398,142,0x110e1b,252,0);
 if(hasSave){
 title(1,480,466,choice==0?"<   Continue   >":"<   Begin anew   >",GOLD);
 center(0,480,508,"Left / Right     Choose          Enter     Confirm",MILK);
 }else{
 frame(322,457,316,54,0x312033,246);
 center(1,480,483,"Enter    Open the book",GOLD);
 }
 }else{
 fog(0,91,0x130e20,205,1);title(3,480,41,chapter[page],GOLD);
 fog(343,77,0x130f20,249,0);box(0,420,W,120,0x130f20,249);
 rule(480,401,600);center(2,480,433,story[page][0],MILK);center(2,480,466,story[page][1],MILK);
 text(0,42,508,"Tab    Skip tale",0xd7b483);center(0,480,508,(char*[]){"","I   /   V","II   /   V","III   /   V","IV   /   V","V   /   V"}[page],0xd9af71);
 char *s=page==5?"Enter    Begin Chapter I":"Enter    Turn page";
 text(0,913-len(0,s),508,s,GOLD);diamond(930,508,6,GOLD);}
 }}

