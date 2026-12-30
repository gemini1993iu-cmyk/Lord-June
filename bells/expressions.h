// Registration for each complete bust. The eyes are already in the art.
// Measure inner and outer corners along the local lash line, with the
// heights of the upper and lower arcs relative to that line.
typedef struct {int x0,y0,x1,y1;float top,base;} Lash;
typedef struct {Anchor pin;int crown;Lash lids[2];} JuneFit;
static const JuneFit juneFit[STANCES]={
 [AT_REST]   ={{400,185,0},28,{{356,186,390,188,7.5,3.5},{417,187,437,181,6.1,3.7}}},
 [AT_CHIN]   ={{394,183,0},28,{{347,192,379,189,7.8,3.9},{407,183,429,172,6.8,4.2}}},
 [AT_COLLAR] ={{396,170,0},26,{{354,175,388,174,8.4,4.6},{415,171,435,166,7.5,4.5}}},
 [PALM_UP]   ={{442,182,0},22,{{396,185,428,186,7.9,4.3},{455,185,475,177,6.9,4.2}}},
 [HEAD_BOWED]={{398,243,0},41,{{0},{0}}},
 [DEFYING]   ={{405,210,0},29,{{362,213,398,215,5.9,4.7},{428,210,447,201,5.6,4.2}}},
 [HALF_SMILE]={{411,175,0},23,{{366,182,400,177,7.3,3.6},{426,172,446,161,6.7,4.5}}},
 [PLEDGE]    ={{405,176,0},23,{{360,182,394,182,7.4,4.7},{420,180,438,171,6.2,4.6}}}
};
static int stanceFor(Pose p){
 static const byte voice[FEELINGS]={
  [LISTEN]=AT_REST,[STEEL]=PLEDGE,[FLINCH]=AT_COLLAR,[LOSS]=HEAD_BOWED,
  [TENDER]=HALF_SMILE,[FURY]=DEFYING,[SHAME]=HEAD_BOWED,[FEAR]=AT_COLLAR,
  [RELIEF]=HALF_SMILE,[DOUBT]=AT_CHIN,[PLEA]=PALM_UP
 };
 if(!p.speaking){
  if(p.mood==PLEA||p.mood==TENDER)return AT_REST;
  if(p.mood==STEEL)return AT_REST;
 }
 return voice[p.mood];
}

// Only the travelling lid is drawn during a blink. Leave all uncovered
// texels alone. In particular, a held open eye is exactly the painting.
static U juneLid(U original,Eyelid eye,Lash l,float x,float y,float close){
 if(!close||!l.x1||x<l.x0-1||x>l.x1+1)return original;
 float k=clamp((x-l.x0)/(l.x1-l.x0),0,1);
 float arc=4*k*(1-k),centre=l.y0+k*(l.y1-l.y0);
 float upper=centre-l.top*arc,lower=centre+l.base*arc;
 if(y<upper-2||y>lower+2)return original;
 float settled=centre+(l.base-.8f)*arc;
 float lid=upper+(settled-upper)*close;
 float cover=hi(smooth((lid-y+1.35f)/1.8f),
                 smooth((y-lower+1.25f+2*close*arc)/2)*smooth((close-.46f)/.48f));
 float feather=smooth((y-upper+2)/2)*smooth((lower-y+2)/2)*smooth(arc*3.8f);
 float a=feather*cover*smooth(close*5);
 if(a<=0)return original;
 float u=(x-eye.pin.x)*2+100,v=(upper-eye.pin.y)*2+60,w=(lower-eye.pin.y)*2+60;
 // Re-sample the upper fold and the cheek as the lid rolls over
 // the eye. Let the crease taper into each corner with the lashes.
 float h=smooth((y-upper)/(lower-upper+1));
 float uv=v-7.4f+4*h;
 U brow=mix(lidSample(eye,u-2,uv),lidSample(eye,u+2,uv),128);
 U cheek=mix(lidSample(eye,u-2,w+3.f+4*h),lidSample(eye,u+2,w+3.f+4*h),128);
 U skin=mix(brow,cheek,95+109*h);
 float q=.98f+.088f*arc-.135f*h;
 skin=tint(skin,q+.018f,q,q-.012f);
 U stroke=lidSample(eye,u,v+1.2f);
 U ink=mix(tint(stroke,.63f,.56f,.56f),tint(skin,.28f,.20f,.21f),134);
 float lash=smooth((.90f+.89f*arc-fabsf(lid-y))/1.37f);
 U painted=mix(skin,ink,lash*232);
 return mix(original,painted,a*256);
}
