// One print treatment for the whole cast. Work at the native resolution
// once, before interpolation, so strokes stay attached during a close-up.
static float valueOf(U c){
 return ((c>>16&255)*.26f+(c>>8&255)*.60f+(c&255)*.14f);
}
static U vellumTone(U c,float path,float hatch){
 float v=valueOf(c);
 // Taper the ends of the range. The brightest elves and the most deeply
 // shaded guards both sit under the same warm key and cool sky light.
 float tone=13+.875f*v-9*smooth((v-201)/48);
 float edge=clamp(path,0,38);
 float ink=clamp(tone-.46f*edge+2.45f*sinf(.234f*tone)+hatch,8,240);
 U a=0x10111e,b=0x604339,d=0xe4ae79,e=0xffefd2;
 U ramp=ink<73?mix(a,b,ink*256/73):
        ink<174?mix(b,d,(ink-73)*256/101):mix(d,e,(ink-174)*256/66);
 float sat=.70f-.20f*smooth((v-176)/58);
 float shade=ink-.42f*valueOf(ramp);
 return rgb(shade+.42f*(ramp>>16&255)+sat*((c>>16&255)-v),
            shade+.42f*(ramp>>8&255)+sat*((c>>8&255)-v),
            shade+.42f*(ramp&255)+sat*((c&255)-v));
}
static void printPortrait(Img a,int id){
 int w=a.w,h=a.h;
 U *copy=malloc(w*h*sizeof(U));if(!copy)exit(7);
 memcpy(copy,a.p,w*h*sizeof(U));
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  int n=x+y*w;
  U c=copy[n];unsigned alpha=c>>24;
  if(!alpha)continue;
  // Exclude equipment beyond the bust when it doesn't belong in the room.
  if(id==84&&x>237)alpha*=1-smooth((x-237)/18.f);
  if(id==75)alpha*=1-smooth((x-277)/23.f);
  if(id==96)alpha*=1-smooth((x-277)/21.f);
  if(id==104)alpha*=1-smooth((x-248)/17.f);
  if(id==89){
   if(x>234)alpha*=1-smooth((x-234)/35.f);
   if(y<192)alpha*=smooth((x-90-.25f*y)/3.5f+hi(0,y-178)*.66f);
  }
  if(id==107&&x<122)alpha*=smooth((x-101)/21.f);
  float diff=0;
  if(x>0&&x<w-1&&y>0&&y<h-1)
   diff=(valueOf(copy[n+1])+valueOf(copy[n-1])+valueOf(copy[n+w])+valueOf(copy[n-w]))*.25f-valueOf(c);
  float grain=((x*31+y*47+x*y*23)%19-9)*.29f;
  float texture=grain-(1-smooth((valueOf(c)-45)/109))*(((x+y*2)%5==0)?3.f:0.f);
  a.p[n]=(alpha<<24)|vellumTone(c,diff,texture);
 }
 free(copy);
}
