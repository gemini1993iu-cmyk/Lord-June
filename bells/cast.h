// The portrait is the costume reference. Keep native LPC skin shading and
// four directions. The two fighting actors retain the Bells action sheets.
static Img folk[27];
typedef struct {int id; U cloth,hair,cap,trim; int layers[20];} Costume;
static const Costume wardrobe[]={
 // Cloth, hair, headwear and trim are dyed independently.
 {1,0x422f29,0xb5855c,0x614332,0xb38a44,{28,0,31,34,2,24,14,15,27,6,-1}},
 {2,0x67473d,0x4d2c21,0,0x989aae,{28,0,30,33,4,23,22,10,27,50,-1}},
 {3,0x18456a,0x63361f,0xb7bdc4,0xefad39,{28,0,30,33,4,23,26,49,22,20,45,42,-1}},
 {4,0x71432d,0x5b3422,0xb14926,0x945936,{13,1,32,35,4,37,12,40,19,-1}},
 {5,0x744b34,0xcf9655,0x65402c,0x8e302f,{28,1,32,35,4,37,15,27,14,-1}},
 {7,0x8a6856,0x5e3b24,0x929ba4,0x707283,{0,30,34,4,23,25,21,45,-1}},
 {8,0xb0a27a,0x563424,0xe2bb46,0x8a673b,{0,29,34,4,24,10,18,-1}},
 {16,0x815437,0x7b442f,0,0x906434,{0,30,34,4,24,9,21,-1}},
 {17,0xdfdfcc,0x473533,0x94a1ae,0x68687a,{28,0,31,34,4,24,10,5,47,27,-1}},
 {18,0xdde2dd,0x98816e,0xacb8c4,0x7c8799,{28,1,32,35,4,36,14,47,27,-1}},
 {19,0x60332a,0x63412d,0x492722,0x52342c,{28,1,32,35,4,37,11,15,27,-1}},
 {20,0x794228,0xd4d5d0,0,0xb07c3a,{0,29,34,2,25,21,8,6,-1}},
 {21,0xaf3926,0x4f372e,0xca3826,0xd7ab50,{28,0,29,34,4,24,9,40,27,19,-1}},
 {22,0xb52020,0x5c3421,0x56647c,0xe1a63d,{28,0,30,33,4,23,26,49,22,20,46,42,27,-1}},
 {23,0xaa392b,0x8a5331,0xa1a1a7,0xa4a8b0,{0,30,33,4,23,49,39,24,19,-1}},
 {24,0x6b351f,0xb6bcc2,0x342832,0xa97c3e,{13,1,32,35,4,37,12,40,-1}},
 {25,0x26606a,0x804226,0x286372,0xdeae5a,{28,0,30,34,4,24,10,5,41,42,27,19,-1}},
 {26,0x855a2d,0x5f351c,0xb5874d,0xad7f3c,{0,29,34,4,24,10,5,40,21,-1}}
};
static void dressCourt(void){
 Img layer[51];
 each(i,layer){
  char name[24];sprintf(name,"lpc%d.png",i);layer[i]=load(name);
  if(layer[i].w!=128||layer[i].h!=256)exit(7);
 }
 each(j,wardrobe){
  Costume a=wardrobe[j];
  int i=a.id;
  folk[i]=(Img){128,256,calloc(128*256,sizeof(U))};
  for(int k=0;a.layers[k]>=0;k++){
   int id=a.layers[k],hair=(id>=5&&id<=14)||id==50;
   U dye=hair?a.hair:(id==15||id==18||id==39||id==40||id==41||id==45||id==46||id==47)?a.cap:
     (id==19||id==21||id==22||id==27)?a.trim:
     (id==24||id==25||id==28||id==31||id==32||id==36||id==37)?a.cloth:
     (id==29||id==30)?0x433b48:(id==34||id==35)?0x683c26:id==42&&i==25?0xfaf2d0:0;
   if((i==1||i==5||i==19)&&id==27)dye=a.cloth;
   if(i==22&&id==27)dye=a.cloth;
   if(i==21&&id==27)dye=0x765595;
   for(int p=0;p<128*256;p++){
    U c=layer[id].p[p];if((c>>24)<100)continue;
    if(dye){
     float v=(.46f*(c>>16&255)+.38f*(c>>8&255)+.16f*(c&255));
     float t=v/(hair?134:id==47?68:id==41||id==42?101:id==24||id==37?126:199);
     c=0xff000000|mix(tint(dye,t,t,t),0x180f24,t<.39?98:12);
    }
    folk[i].p[p]=c;
   }
  }
 }
 each(i,layer)free(layer[i].p);
}
