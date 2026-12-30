// The hood and robe come from face0. Build the four costume plates once
// at load time. All coordinates here are in the native painting, before
// framing, reflection, colour grading or the character's head movement.
enum Stance {AT_REST, AT_COLLAR, AT_CHIN, PALM_UP, STANCES};
static Img junePlate[STANCES],iris;
static U layInk(U dst,U src,int opacity){
 int k=((src>>24)*opacity+127)/255;
 if(k>=255)return src;
 if(!k)return dst;
 int a=k+((dst>>24)*(255-k)+127)/255;
 return (a<<24)|mix(dst,src,k*256/a);
}
static U robeTexel(Img art,int x,int y){
 // Continue the two seams under the former props using the unbroken
 // folds at the opposite shoulder and the central panel of the robe.
 int v=y<282?y:282-(y-282)/3;
 U c=art.p[x+v*art.w];
 if(v<148)return c;
 float dx=x-(162-(v-196)*.478f);
 if(v<206&&x>116&&x<199){
  // Carry the rim of the hood through to its clasp. Continue the
  // grain below it from the left breast of the same painting.
  float brush=smooth((34-fabsf(dx))/11)*smooth((v-148)/13.f);
  brush*=smooth((171+.71f*(v-151)-x)/4);
  if(brush>0){
   U velvet=art.p[143+(x-162)/3+(v-7)*art.w];
   U fold=art.p[(113+(x-162)/3)+(v+2)*art.w];
   float border=171+(x-162)*.11f;
   U fill=0xff000000u|mix(velvet,fold,smooth((v-border)/3)*256);
   if(fabsf(v-border)<1.1f)fill=0xff130f14;
   c=layInk(c,fill,255*brush);
  }
 }
 if(v>=193&&x<174){
  float k=smooth((v-193)/10.f)*smooth((25-fabsf(dx))/14);
  if(v>=227)k=hi(k,smooth((v-227)/16.f)*smooth((161-x)/23.f));
  int tx=x<95?331-x:243-(x-95)*.75f;
  U cloth=art.p[tx+v*art.w];
  if(x<80&&v<251)k*=smooth((v-232)/19.f);
  if(k>=1)return cloth;
  if(k>0)c=layInk(c,cloth,255*k);
 }
 return c;
}
static void fitHand(Img out,int pose){
 // A raised palm comes from the courtier. For the two closed gestures
 // use the cloak grip, with the wrist and sleeve anchored to the elbow.
 int ask=pose==PALM_UP,high=pose==AT_CHIN;
 Img hand=faces[ask?25:104];
 float wristX=ask?291:high?201:179,wristY=ask?217:high?211:232;
 float elbowX=ask?239:high?114:92,elbowY=ask?299:high?298:288;
 float vx=elbowX-wristX,vy=elbowY-wristY,L=sqrtf(vx*vx+vy*vy);
 vx/=L;vy/=L;
 float angle=ask?-.14f:high?.21f:.48f;
 float co=cosf(angle),si=sinf(angle),size=ask?1.1f:.91f;
 for(int y=125;y<=335;y++)for(int x=41;x<396;x++){
  U *dst=&out.p[x+y*out.w];
  float dx=x-wristX,dy=y-wristY,t=dx*vx+dy*vy,r=dx*vy-dy*vx;
  float w=19+clamp(t/L,0,1)*15+1.4f*sinf(t*.18f);
  float edge=hi(fabsf(r)-w,hi(-t-3+fabsf(r)*.12f,t-L-17+r*r/37));
  if(edge<2){
   int u=clamp(101+22*r/w,78,124),v=209+clamp((int)(t*.34f),0,42);
   U fabric=faces[0].p[v*410+u];
   float shade=clamp(.82f-.38f*r/w,.42f,1.3f);
   float fold=1+.18f*cosf(.18f*t+r*.084f+2*sinf(.02f*t))+.13f*cosf(.39f*t+r*.22f);
   U coat=tint(inks(fabric,0,0,104,211),shade*fold,shade*fold,shade*fold);
   if(t<8)coat=t<0||t>5?0x160f14:tint(0xc8b89a,shade,shade,shade);
   coat=mix(coat,0x100c14,235*smooth((edge+2)/2));
   *dst=layInk(*dst,0xff000000u|coat,255*smooth(1-edge));
  }
  float sx=(co*dx+si*dy)/size+(ask?276:209);
  float sy=(co*dy-si*dx)/size+(ask?236:195);
  if(ask){
   if(sx<270||sx>=343||sy<192||sy>251||sy>244+(sx-273)*.85f||
      sx<270+hi(0,225-sy)*.71f)continue;
  }else{
   if(sy<126||sy>=205||sx<187||sx>234)continue;
   float x1=sy<138?194-(sy-129)*.44f:sy<149?190:187+(sy-149)*.15f;
   float x2=sy<135?209+(sy-129)*1.35f:sy<147?215+(sy-135)*1.33f:sy<154?227:sy<169?232:229-(sy-169)*.22f;
   if(sx<x1||sx>x2||sy>188+(sx-191)*.59f)continue;
  }
  U *tex=hand.p+(int)sx+(int)sy*hand.w;
  int fx=256*(sx-(int)sx),fy=256*(sy-(int)sy);
  U c=mix(mix(tex[0],tex[1],fx),mix(tex[400],tex[401],fx),fy)|(tex[0]&0xff000000u);
  if(ask)c=(c&0xff000000u)|tint(c,1,1.12f,1.24f);
  *dst=layInk(*dst,c,255);
 }
}
static void rigJune(void){
 iris=load("iris.png");
 Img original=faces[0];
 if(original.w!=410||original.h!=410||iris.w!=512||iris.h!=512||
    faces[25].w!=400||faces[104].w!=400)exit(7);
 for(int i=0;i<STANCES;i++){
  U *cloth=malloc(410*410*sizeof(U));if(!cloth)exit(7);
  junePlate[i]=(Img){410,410,cloth};
  if(!i){
   for(int y=0;y<410;y++)for(int x=0;x<410;x++)
   {
    U c=robeTexel(original,x,y);
    cloth[y*410+x]=(c&0xff000000u)|inks(c,0,0,x,y);
   }
  }else{
   memcpy(cloth,junePlate[0].p,410*410*sizeof(U));
   fitHand(junePlate[i],i);
  }
 }
 faces[0]=junePlate[0];free(original.p);
}
