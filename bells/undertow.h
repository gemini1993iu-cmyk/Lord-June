// Original, byte-identical artwork and its source ledger travel together.
// The expedition has its own creatures. No hunter or surface actor indices here.
enum {RAT, STING, REACHER, GNAWER, MIRE, HUSH, GAUNT, EEL, REAPER, CINDER, KINDS};
enum {RED_SCROLL, ALE_LETTER, SILVER_KEY, BLACK_BOOK, MOTH_PIN, COPPERS, CHAIN_COAT,
      BOOTS, BAND, WOOD_SHIELD, BRASS_KEY, AXE_HEAD, IRON_CAGE, PAPER, ANVIL,
      COFFER, BONES, BIER, AMBER, WISP, GOLD_PILE, MALLET, FLOWER, STRAW, FIRE};
enum {FATHER=9, IMPOSTOR=10};
static Img tracks[KINDS][15],shades[11],findings[32],ford,mere;
typedef struct {
 const char *name,*note;
 int rest,attack,fall,scale,speed,ranged;
 U light;
} Denizen;
// Rest, attack and death clips in archive order. Scale is percent of original.
static const Denizen kin[]={
 {"Tallow rat","I found candle grease on its teeth. When the last lamp goes out the little feet stop running. They are already here.",3,7,3,208,17,0,0xe9a878},
 {"Glass sting","The shell is clear enough to see a vein beat under it. When the tail uncurls, get out from under the point.",3,5,0,178,12,0,0x98df6b},
 {"Well tongue","The tip taps an old signal on the stone. Two, a pause, one. Something down the shaft has been listening to the watch.",1,6,6,169,1,0,0x8fdacf},
 {"Hide eater","It wears a drover's belt. There are two new holes in it, punched wider apart than the span of my hand.",3,4,0,172,4,0,0xd0d776},
 {"Marl husk","Clay closes over the face first. It spits across a channel. Keep moving after it draws its arm back.",1,5,7,165,-5,1,0xe0ac58},
 {"Hush","A voice trapped in a cast of river silt. Its cry goes straight through oak. Step clear or catch it with a timed parry.",3,3,0,165,0,1,0x84e6ed},
 {"Night flenser","Look for the white mask above the rags. It learned to scrape names off the wall before it learned to use those fingers on us.",2,2,5,156,16,0,0xb3cdff},
 {"Weir eel","It crosses dry stone on its belly. I found a brass buckle from a cattle strap in the skin it shed beside the weir.",1,6,0,158,12,0,0x73e0aa},
 {"Toll reaper","The edge of its hook is sharp on the inside. On the outside somebody has cut a little notch for every boat.",3,12,0,136,6,0,0xb59af1},
 {"Cinder lung","It breathes through the cracks in the vault. The first puff lights the wick. The second is aimed at the hand that holds it.",2,3,6,140,2,1,0xff8c40}
};
static const int habitat[6][4]={
 {RAT,STING,GNAWER,MIRE}, {STING,REACHER,EEL,MIRE}, {REACHER,EEL,GNAWER,HUSH},
 {MIRE,GNAWER,GAUNT,CINDER}, {GAUNT,HUSH,REAPER,GNAWER}, {REAPER,GAUNT,CINDER,HUSH}
};
static int clipCount(int k){return kin[k].rest+kin[k].attack+kin[k].fall;}
static void loadUndertow(){
 char path[24];
 each(k,kin){
  if(clipCount(k)>countof(tracks[k]))abort();
  for(int f=0;f<clipCount(k);f++){
   sprintf(path,"pit%d_%d.png",k,f);tracks[k][f]=load(path);
  }
 }
 each(i,shades){sprintf(path,"shade%d.png",i);shades[i]=load(path);}
 each(i,findings){sprintf(path,"find%d.png",i);findings[i]=load(path);}
 // The ring arrived on a black, grey-edged inventory tile. Expose
 // the gold and the opening so the cord and paper can show through.
 Img ring=findings[BAND];
 for(int y=0;y<ring.h;y++)for(int x=0;x<ring.w;x++){
  U *a=ring.p+y*ring.w+x;
  if(x<5||y<5||x>=ring.w-5||y>=ring.h-5||(*a>>16&255)<29)*a=0;
 }
 ford=load("ford.jpg");mere=load("mere.jpg");
}
static void plate(Img a,int x,int y,int size){
 float scale=size/hi(a.w,a.h);
 int w=hi(1,roundf(a.w*scale)),h=hi(1,roundf(a.h*scale));
 sprite(a,x-w/2,y-h/2,w,h,0,0,a.w,a.h,0,0);
}
static void firelight(int x,int y,int d){
 glow(x,y-d/6,d,0xff8231,73+13*sinf(now*9)+8*sinf(now*17));
 plate(findings[FIRE+(int)(now*11)%8],x,y,d);
}
