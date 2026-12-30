// Each cell is one finished painting, including both eyes, both shoulders,
// the near elbow, the hand and the folds it pulls into the garment.
enum Stance {
 AT_REST, AT_CHIN, AT_COLLAR, PALM_UP,
 HEAD_BOWED, DEFYING, HALF_SMILE, PLEDGE, STANCES
};
enum { JUNE_TILE=627 };
static Img junePlate[STANCES];

// One source texel on a typical cast member covers about two and a
// half display pixels. June's larger cells put three samples across
// that width. Resolve in portrait space, before breathing or lighting.
enum { JUNE_PRINT=JUNE_TILE/3 };
_Static_assert(3*JUNE_PRINT==JUNE_TILE,"Complete print cells");
static void printJune(Img a){
 Img block={JUNE_PRINT,JUNE_PRINT,malloc(JUNE_PRINT*JUNE_PRINT*sizeof(U))};
 if(!block.p)exit(7);
 for(int y=0;y<JUNE_PRINT;y++)for(int x=0;x<JUNE_PRINT;x++){
  float w=0,r=0,g=0,b=0,low=255;
  for(int j=0;j<3;j++)for(int i=0;i<3;i++){
   U c=a.p[(3*y+j)*a.w+3*x+i];
   unsigned alpha=c>>24;
   if(alpha<5)continue;
   if(alpha>=250)alpha=255;
   r+=alpha*(c>>16&255);g+=alpha*(c>>8&255);b+=alpha*(c&255);
   w+=alpha;
   if(alpha>127)low=lo(low,valueOf(c));
  }
  U *dst=&block.p[y*JUNE_PRINT+x];
  if(!w){*dst=0;continue;}
  r/=w;g/=w;b/=w;
  float v=.26f*r+.60f*g+.14f*b;
  float ink=clamp(v-low,0,68)*.402f;
  float wool=smooth((lo(g,b)-r)/9.f);
  float skin=smooth((r-b-6)/40.f);
  float key=1+.31f*smooth((v-65)/134);
  float tone=(v-142)*key+142-ink;
  *dst=((U)((w+4)/9)<<24)|rgb(tone+(r-v)*.77f-25*wool,
                             tone+(g-v)*.83f+19*wool+2*skin,
                             tone+(b-v)*.78f+27*wool+2*skin);
 }
 // On the reduced grid, pool ink along creases and break up the
 // midtones. Work from an untouched buffer to keep edges symmetric.
 U *paint=malloc(JUNE_PRINT*JUNE_PRINT*sizeof(U));
 if(!paint)exit(7);
 memcpy(paint,block.p,JUNE_PRINT*JUNE_PRINT*sizeof(U));
 for(int y=2;y<JUNE_PRINT-2;y++)for(int x=2;x<JUNE_PRINT-2;x++){
  int i=y*JUNE_PRINT+x;
  U c=paint[i];
  if(!(c>>24))continue;
  float v=valueOf(c),sum=0;
  for(int j=-2;j<=2;j++)for(int k=-2;k<=2;k++){
   U p=paint[i+j*JUNE_PRINT+k];
   sum+=p>>24?valueOf(p):v;
  }
  float cut=clamp(v-sum/25,-32,29);
  float dry=smooth((v-25)/57)*(1-smooth((v-198)/38));
  unsigned bits=(unsigned)i*0x9e3779b1u;
  bits=(bits^(bits>>15))*0x85ebca6bu;
  float speck=(int)(bits>>24)-128;
  float tooth=dry*(speck*.040f-(speck>120?20:0));
  float delta=tooth+cut*.53f+4.8f*sinf(v*.123f)+5*smooth((v-133)/72);
  block.p[i]=(c&0xff000000)|rgb((c>>16&255)+delta,(c>>8&255)+delta,(c&255)+delta);
 }
 free(paint);
 // Print on the cast's grid. Preserve the original UV coordinates so
 // the eyelid curves, hand contacts and the quay all stay registered.
 printPortrait(block,0);
 for(int y=0;y<JUNE_TILE;y++)for(int x=0;x<JUNE_TILE;x++){
  int u=clamp(x-1,0,JUNE_TILE-4),v=clamp(y-1,0,JUNE_TILE-4);
  int x1=u/3,y1=v/3,x2=lo(JUNE_PRINT-1,x1+1),y2=lo(JUNE_PRINT-1,y1+1);
  int kx=(u%3)*256/3,ky=(v%3)*256/3;
  U *t=block.p+y1*JUNE_PRINT,*b=block.p+y2*JUNE_PRINT;
  U colour=mix(mix(t[x1],t[x2],kx),mix(b[x1],b[x2],kx),ky);
  unsigned top=(t[x1]>>24)*(256-kx)+(t[x2]>>24)*kx;
  unsigned bottom=(b[x1]>>24)*(256-kx)+(b[x2]>>24)*kx;
  unsigned alpha=(top*(256-ky)+bottom*ky+32768)>>16;
  a.p[y*a.w+x]=(alpha<<24)|colour;
 }
 free(block.p);
}

static void rigJune(void){
 static const char *sheet[]={"june-dialogue.png","june-emotion.png"};
 _Static_assert(countof(sheet)*4==STANCES,"Four poses per sheet");
 each(i,sheet){
  Img source=load((char*)sheet[i]);
  if(source.w!=2*JUNE_TILE||source.h!=2*JUNE_TILE)exit(7);
  for(int j=0;j<4;j++){
   Img a={JUNE_TILE,JUNE_TILE,malloc(JUNE_TILE*JUNE_TILE*sizeof(U))};
   if(!a.p)exit(7);
   int base=(j/2*source.w+j%2)*JUNE_TILE;
   for(int y=0;y<a.h;y++)memcpy(a.p+y*a.w,source.p+base+y*source.w,a.w*sizeof(U));
   printJune(a);
   junePlate[i*4+j]=a;
  }
  free(source.p);
 }
 faces[0]=junePlate[AT_REST];
}
