// Aperture in native eye widths, gaze, brow lift, mouth corners and lean.
// All offsets are source texels. The painted eyelid is the closed position.
typedef struct {float open,look,lift,corner,lean;int stance;} Reading;
static const Reading readingPose[FEELINGS]={
 [LISTEN]={.80,.30,.8,0,0,AT_REST},
 [STEEL]={.69,.39,-.1,-.1,4,AT_COLLAR},
 [FLINCH]={1.05,.13,2.5,-.7,-6,AT_COLLAR},
 [LOSS]={.42,.03,1.3,-1.3,-2,AT_COLLAR},
 [TENDER]={.77,.21,1.1,1.7,3,PALM_UP},
 [FURY]={.63,.43,-.5,-1.2,7,AT_REST},
 [SHAME]={.29,-.06,.1,-.9,-5,AT_REST},
 [FEAR]={1.08,.32,2.8,-1.6,-8,AT_REST},
 [RELIEF]={.85,.22,1.3,2.1,0,AT_COLLAR},
 [DOUBT]={.90,.35,1.4,-.7,-3,AT_CHIN},
 [PLEA]={1,.27,2.3,.5,5,PALM_UP}
};
static int stanceFor(Pose p){
 if(!p.speaking&&(p.mood==TENDER||p.mood==PLEA))return AT_COLLAR;
 if(p.speaking&&p.mood==LISTEN)return PALM_UP;
 return readingPose[p.mood].stance;
}
static U gaze(U original,float x,float y,Reading r,float blink){
 int side=x>104;
 Lid eye=lids[0][side];
 float u=(x-eye.x)/eye.rx,dist=1-u*u;
 if(dist<=0||blink>=.999f)return original;
 float v=y-eye.y-eye.tilt*u;
 float arch=dist*(1.21f-.21f*dist),aperture=(1-blink)*r.open;
 float base=2*arch,top=base-1.87f*eye.ry*aperture*arch;
 if(v>base+2||v<top-2.5f)return original;
 float sclera=smooth((v-top)/3);
 U c=mix(0x79584d,side?0xcaa88a:0xd2b79e,sclera*255);
 float radius=eye.ry*1.08f;
 float dx=(u-r.look)*eye.rx/(side?radius*.83f:radius);
 float dy=(v+eye.ry*.46f)/radius,d=dx*dx+dy*dy;
 if(d<1.16f){
  int col=256+(int)(dx*122),row=256+(int)(dy*122);
  U blue=iris.p[row*iris.w+col];
  U h=tint(blue,.43f,.57f,.58f);
  h=mix(0x100f17,h,220*smooth((1.01f-d)*4));
  h=mix(h,0xfce7c2,211*smooth(1-(sq(dx+.28f)+sq(dy+.28f))/.098f));
  c=mix(c,h,255*smooth((1.16f-d)*4));
 }
 float inside=smooth((base+1-v)/2)*smooth((v-top+1)/2);
 U result=mix(original,c,255*inside);
 return mix(result,0x27191b,236*smooth(2.2f-fabsf(v-top))*smooth(dist*4)*smooth(aperture*5));
}
static float expressionY(float x,float y,Reading r,Pose p){
 if(y>96&&y<117&&x>187&&x<234){
  float side=x<217?202:227;
  float lift=r.lift+(p.mood==DOUBT?(x<217?1.6f:-1.3f):0);
  return lift*smooth((y-96)/11)*smooth((116-y)/4)*smooth((15-fabsf(x-side))/5);
 }
 if(y>140&&y<157&&x>189&&x<223){
  float k=smooth((y-140)/6)*smooth((157-y)/5)*smooth((17-fabsf(x-206))/6);
  float corner=smooth(fabsf(x-206)/10);
  return k*(r.corner*corner-((p.speaking||p.mood==FEAR)?.9f:0)*(1-corner)*smooth((y-147)/3));
 }
 return 0;
}
