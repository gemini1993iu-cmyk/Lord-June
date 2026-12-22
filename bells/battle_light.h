// Bilinear filtering in premultiplied colour space. Limit samples to one
// frame even when the adjacent frame has an opaque pixel on its first row.
static void actorImage(Img im,int x,int y,int size,int u,int v,int w,int hurt){
 if(foot){sprite(im,x,y,size,size,u,v,w,w,0,hurt?0xffdbc0:0);return;}
 #ifdef CHECK_ATLAS
 if(!im.p||u<0||v<0||u+w>im.w||v+w>im.h||size<=0)abort();
 #endif
 float s=(float)w/size;
 for(int j=hi(0,-y);j<lo(size,H-y);j++){
  float t=clamp((j+.5f)*s-.5f,0,w-1.001f);
  U *r=im.p+(v+(int)t)*im.w+u;
  int fy=(t-(int)t)*256;
  for(int k=hi(0,-x);k<lo(size,W-x);k++){
   float f=clamp((k+.5f)*s-.5f,0,w-1.001f);
   U *a=r+(int)f,c[]={a[0],a[1],a[im.w],a[im.w+1]};
   if(!((c[0]|c[1]|c[2]|c[3])>>24))continue;
   int fx=(f-(int)f)*256;
   unsigned alpha=0,R=0,G=0,B=0;
   for(int n=0;n<4;n++){
    unsigned m=((c[n]>>24)*(n&1?fx:256-fx)*(n&2?fy:256-fy))>>8;
    alpha+=m;R+=m*(c[n]>>16&255);G+=m*(c[n]>>8&255);B+=m*(c[n]&255);
   }
   if(!alpha)continue;
   // Cross-light every moving surface, including June's composited gear.
   float z=1-j/(float)size,side=k/(float)size;
   float flame=(x+size/2<576?1-side:side);
   float hot=z*(flame+.22f),sky=z*(1-flame);
   float invA=1.f/alpha,gray=(R+G*2+B)*.25f*invA;
   float rim=clamp(1-alpha/60928.f,0,1)*hot;
   U value=rgb(9+gray*.18+(R*invA)*(.69+hot*.57)+rim*67,
               7+gray*.17+(G*invA)*(.74+hot*.29+sky*.17)+rim*46,
               10+gray*.15+(B*invA)*(.81+sky*.53)+rim*34);
   if(hurt)value=mix(value,0xffe3bd,151);
   U *q=pix+(j+y)*W+k+x;*q=mix(*q,value,alpha>>8);
  }
 }
}
static void groundShadow(int x,int y,int r,int a){
 int h=hi(1,r*.36);
 for(int j=-h;j<=h;j++)for(int k=-r;k<=r;k++){
  float z=1-sq(j/(float)h)-sq(k/(float)r);
  if(z<=0||(unsigned)(x+k)>=W||(unsigned)(y+j)>=H)continue;
  U *v=pix+(j+y)*W+x+k;*v=mix(*v,0x140f1a,(int)(a*z*z));
 }
}
// Integrate blade exposure in polar coordinates over the shutter interval.
// The trailing edge narrows and softens with age. Never sample dotted lines.
static void edgeBlur(int x,int y,float theta,float time,int length,int side,U shade){
 float q=clamp(time,0,1),amp=sinf(q*PI),head=theta+side*(1.25f-q*2.2f);
 float co=cosf(head),si=sinf(head),span=2.05f*(1-q*q)+.16f;
 int mx=length+13;
 for(int j=-mx*2/3;j<=mx*2/3;j++)for(int k=-mx;k<=mx;k++){
  float dx=k,dy=j*1.68f,r=sqrtf(dx*dx+dy*dy);
  if(r>mx||r<length*.44f||(unsigned)(x+k)>=W||(unsigned)(y+j)>=H)continue;
  float age=atan2f(side*(si*dx-co*dy),co*dx+si*dy)/span;
  if(age<0||age>=1)continue;
  float t=1-age,outer=length-age*11,band=(r-outer),w=3+9*t;
  float intensity=amp*t*smooth((1-t)*19);
  float body=clamp(1-fabsf(band+5*t)/(w+1),0,1);
  float soft=clamp(1-fabsf(band+11*t)/(length*.44f),0,1);
  U *p=pix+(y+j)*W+k+x;
  *p=mix(*p,shade,(int)((167*body+51*soft)*intensity));
  *p=mix(*p,0xfffdee,(int)(244*intensity*clamp(1-fabsf(band)/2.4f,0,1)));
 }
}
