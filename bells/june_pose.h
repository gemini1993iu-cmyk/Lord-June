// Each cell is one finished painting, including both eyes, both shoulders,
// the near elbow, the hand and the folds it pulls into the garment.
enum Stance {
 AT_REST, AT_CHIN, AT_COLLAR, PALM_UP,
 HEAD_BOWED, DEFYING, HALF_SMILE, PLEDGE, STANCES
};
enum { JUNE_TILE=627 };
static Img junePlate[STANCES];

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
   // Apply the same paper and ink pass as the company. Retain some of the
   // original washes, especially the blue-green shadows in the wool.
   printPortrait(a,0);
   for(int y=0;y<a.h;y++)for(int x=0;x<a.w;x++){
    U c=source.p[base+y*source.w+x];
    // The transparent export leaves near-opaque pinholes even over
    // the pupils. Keep anti-aliased silhouettes, seal the interior.
    unsigned alpha=c>>24;
    if(alpha<5){a.p[y*a.w+x]=0;continue;}
    if(alpha>=250)alpha=255;
    int r=c>>16&255,g=c>>8&255,b=c&255;
    float dye=smooth((lo(g,b)-r)/12.f);
    U wash=tint(c,1-dye*.22f,1+dye*.42f,1+dye*.39f);
    U *dst=a.p+y*a.w+x;
    *dst=(alpha<<24)|mix(*dst,wash,92+141*dye);
   }
   junePlate[i*4+j]=a;
  }
  free(source.p);
 }
 faces[0]=junePlate[AT_REST];
}
