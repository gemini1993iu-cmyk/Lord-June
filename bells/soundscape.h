// Bed, accent, respective gains, spacing in seconds. All three sound layers
// (bed, distant calls, running water) follow the Ambience slider.
typedef struct {int bed,call;float gain,accent,interval;} Landscape;
static const Landscape scenes[]={
 {133,139,.11,.092,39}, {138,141,.22,.09,36}, {135,139,.20,.10,35}, {136,143,.31,.16,23},
 {133,139,.12,.089,45}, {133,0,.11}, {126,145,.109,.085,27}, {132,140,.21,.125,32},
 {127,0,.15}, {127,0,.25}, {137,139,.157,.10,45}, {133,139,.19,.13,38},
 {133,0,.14}, {138,0,.15}, {132,144,.23,.125,20}, {127,0,.26}, {133,144,.11,.1,29},
 {134,0,.17}, {133,0,.15}, {130,145,.205,.09,23}, {127,0,.23}, {135,0,.095},
 {134,0,.13}, {133,0,.13}, {127,0,.09}, {133,144,.14,.071,36},
 {135,0,.10}, {133,142,.11,.061,31}, {126,139,.28,.18,32}, {127,143,.30,.088,27},
 {128,145,.28,.17,22}, {129,141,.32,.17,29}, {130,144,.25,.132,28}, {131,142,.32,.15,21}
};
_Static_assert(countof(scenes)+8==countof(places),"Every room needs a sound profile");
static void atmosphere(int z){
 static int last=-1,law=-1;
 static float nextCall,nearMark;
 Landscape a=z==REACH?(Landscape){128,145,.22,.12,26}:z==HALL?(Landscape){126,142,.19,.09,34}:scenes[z];
 if(z==33&&g.soulLaw==2)a=(Landscape){133,0,.13};
 if(z==33&&g.soulLaw==3)a=(Landscape){132,140,.26,.136,27};
 if(z==2&&g.soulLaw==2)a.call=0;
 if(last!=z||law!=g.soulLaw){
  last=z;law=g.soulLaw;
  nextCall=now+(z>=28||z==3?2.3f:9+6*rng(z));
  nearMark=now+.7f;
  for(int i=5;i<countof(voices);i++)if(voices[i].id>=139)voices[i].target=0;
 }
 loop(1,a.bed,a.gain*(menu==3||dialog==LUTE_KEYS||dialog==818||dialog==819?.12f:menu||dialog?.49f:duel?.62f:1));
 if(menu||dialog||duel)return;
 if(a.call&&now>=nextCall){
  soundAt(a.call,a.accent,.49f*sinf(now*1.07f));
  nextCall=now+a.interval+8*rng((int)now);
 }
 each(i,thresholds)if(z==thresholds[i].z&&!(g.hollows&(1u<<i))&&now>nearMark&&
      dist(g.x,g.y,thresholds[i].x,thresholds[i].y)<84){
   soundAt(145,.14f,clamp((thresholds[i].x-g.x)/123.f,-.52,.52));nearMark=now+32;
   nextCall=hi(nextCall,now+8);
 }
}
