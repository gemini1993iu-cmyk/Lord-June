// Two readings per leaf. Leave the print fixed so the border stays in register.
typedef struct {float t;int music,fx;const char *top,*bottom;} Cut;
static const Cut cuts[]={
 {10,0,0,"",""},
 {3.8,0,66,"At dusk in Melior, each family lit a lamp by the river.","The living stayed on the bank. The dead crossed alone."},
 {4,38,69,"One night, Hagaraga saw the lights from Hell.","The demon wanted Melior for himself."},
 {3.5,38,62,"His army came over the mountains at dawn.","By midday, smoke hid the sun."},
 {4.5,36,11,"Iven ferried seven people across the river.","Then he went back to hold the bridge."},
 {4,37,0,"His mother knelt in the mud.","\"Omnia, please. Bring my boy home.\""},
 {3.8,37,66,"Her prayer passed from mouth to mouth.","High above the smoke, the goddess heard."},
 {3.7,36,13,"\"You won't take another soul, Hagaraga.\"","Omnia took a spear and stood beside Iven."},
 {4,36,50,"Seven winters went by. The mill stopped turning.","Blood had frozen solid on the wheel."},
 {3.3,36,73,"The fighting split the hills open.","The sea swept through the streets."},
 {3.8,4,0,"Two thirds of the world lay in ruins.","At the ford, Iven's mother was still praying."},
 {3.8,37,74,"Omnia gathered those prayers into a single light.","That's what we call the Force of Amina."},
 {3.5,37,44,"Hagaraga covered his eyes.","Light slipped between his fingers."},
 {3.8,38,53,"It wound round his wrists and pulled him down.","His whole army went back to Hell with him."},
 {4,4,58,"Omnia sealed the way behind them.","For seven nights we read out the names of the dead."},
 {4.6,37,0,"The seven Iven saved built Mondu by the ford.","His mother lit the first lamp for him."},
 {3.9,0,66,"Mondu still keeps watch at the ford.","Last night, one of the cows didn't come home."},
 {4.1,4,10,"The herdsman whistled. The hill whistled back.","Then he heard his dead wife call him in for supper."}
};
static int stopped;
static void cutTo(int i){
 stopped=0;page=i;age=0;
 if(cuts[i].fx)sound(cuts[i].fx,i==17?.29:.215);

}
typedef struct{int scene;float at;int id;float level,pan;} Cue;
static const Cue scoreHits[]={
 {1,1.6,64,.2,-.48},{3,.61,68,.38,-.37},{3,1.41,49,.3,.21},
 {4,.49,21,.29,.53},{4,.83,12,.32,.42},{4,2.41,72,.29,-.42},
 {6,2.01,66,.22,.18},{7,.48,22,.3,-.61},{7,1.24,12,.36,-.31},
 {7,1.65,72,.26,.54},{7,2.33,11,.43,.39},{7,3.1,22,.26,-.29},
 {8,.35,12,.35,-.5},{8,.68,11,.31,.21},{8,1.68,21,.3,.44},
 {8,1.92,72,.36,.28},{8,2.81,11,.38,.19},{8,3.38,12,.27,-.58},
 {9,.51,72,.36,0},{9,.55,69,.27,0},{9,1.92,73,.25,-.25},
 {11,2.1,46,.38,-.16},{12,.42,69,.31,.31},{13,2.21,62,.46,-.25},
 {14,.47,44,.19,0},{15,2.14,11,.2,-.54},{15,2.81,12,.23,-.53},
 {16,1,10,.25,.23},{16,1.9,10,.26,.23},{17,2,10,.22,-.25}
};
static void movieSound(){
 Cut c=cuts[page];int battle=c.music==36;
 woodEcho=1;scoreLoop(page?TALE_CUE:TITLE_CUE,page<3?4:c.music,stopped?.04:page==17?.045:page==10?.13:battle?.26:.245);
 // Score and discrete Foley only. The outdoor beds carry continuous hiss.
 loop(1,5,0);
 if(stopped)return;
 if((page==1||page==5||page==11||page==17)&&age>.72&&age-dt<=.72)soundAt(page==17?45:42,.18,-.47);
 if((page==1||page==5||page==11)&&age>1.82&&age-dt<=1.82)soundAt(44,.12,.36);
 each(i,scoreHits){Cue h=scoreHits[i];if(page==h.scene&&age>=h.at&&age-dt<h.at)soundAt(h.id,h.level,h.pan);}
}
enum { PW=896, PH=504 };
static Img leaves[8],cover;
static void loadPrints(){
 cover=load("bg0.jpg");
 each(i,leaves){
  char file[24];sprintf(file,"leaf%d.jpg",i);Img a=load(file);
  if(a.w!=PW*3||a.h!=PH*3)exit(8);
  leaves[i]=(Img){PW,PH,malloc(4*PW*PH)};
  for(int y=0;y<PH;y++)for(int x=0;x<PW;x++){
   U r=0,g=0,b=0;
   for(int j=0;j<3;j++)for(int k=0;k<3;k++){
    U c=a.p[(3*y+j)*a.w+3*x+k];r+=c>>16&255;g+=c>>8&255;b+=c&255;}
   leaves[i].p[y*PW+x]=(r/9<<16)|(g/9<<8)|b/9;
  }
  free(a.p);
 }
}
// A shadow passes over the stationary page. Reveal the next leaf inside
// the shadow, keeping the frame and the reader's pool of light continuous.
static void parchment(){
 int k=lo(7,(page-1)/2);float time=age;
 if(!(page&1))time+=cuts[page-1].t;
 float flame=.98+.018*sinf(11*now)+.009*sinf(16*now)+.008*sinf(27*now);
 float cx=PW*(.48+.21*sinf(.59*time-.75)),cy=PH*(.54+.07*cosf(.83*now));
 float reveal=(page&1)&&page<16?smooth(age/.85):1;
 rect(0,0,W,H,0x060d21);
 for(int i=0;i<13;i++)glow(576+535*sinf(i*17.43+now*.042),100+328*rng(i),205,0x345288,37);
 glow(W/2,242,604,0x358dbe,95*flame);
 for(int y=0;y<PH;y++)for(int x=0;x<PW;x++){
  float q=(1-reveal)*1.45-(x+.12f*y)/PW-.16f;
  U c=leaves[k].p[y*PW+x];
  if(q>-.035)c=mix(c,k?leaves[k-1].p[y*PW+x]:0x100c0b,256*smooth(.5+q*16));
  float pool=1/(1+sq((x-cx)/416)+sq((y-cy)/302));
  float a=flame*(1-.82*sq(hi(0,1-fabsf(q)*6)))*(.49+.64*pool);
  pix[(y+10)*W+128+x]=tint(c,a*(.65+.38*pool),a*(.88+.12*pool),a*(1.26-.39*pool));
 }
 for(int i=0;i<68;i++){
  int x=62+rng(i)*76+13*sin(now*.46+i);if(i&1)x=W-x;
  int y=508-fmodf(rng(i+120)*490+now*(7+10*rng(i+53)),490);
  float pulse=.5+.5*sin(i*7+now*1.6);
  glow(x,y,12,0x54d9fa,87*pulse);if(pulse>.59)sparkle(x,y,2,0xa6edff);
 }
 glow(576+278*sin(now*.51),199+82*cos(now*.77),157,k==5?0xffd980:0x629edd,k==5?77:33);
 Cut c=cuts[page];
 title(6,576,*c.bottom?544:560,c.top,CREAM);
 title(6,576,578,c.bottom,CREAM);
 box(80,605,992,1,GOLD,75);box(80,605,992*(page-1+lo(1,age/c.t))/(countof(cuts)-1),2,GOLD,201);
 text(0,80,626,"Left   Back     Enter   Next",SILVER);
 center(2,576,626,((char*[]){"Melior","The ford","A mother's prayer","Seven winters","The sundering","The Force of Amina","The seal","Mondu"})[k],GOLD);
 text(0,820,626,stopped?"Space   Resume     Tab   Skip":"Space   Pause     Tab   Skip",SILVER);
}
