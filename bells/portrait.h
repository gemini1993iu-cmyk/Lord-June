// The framing is given as head centre, top, crop height in thousandths of the source.
// Portraits are generic unit paintings. The ink and cloth palette are applied at draw time.
static Img faces[110],scenery[9],mindscapes[12];
static void loadPortraits(void){
 char name[32];
 each(i,mindscapes){sprintf(name,"echo%d.jpg",i);mindscapes[i]=load(name);}
 each(i,scenery){sprintf(name,"view%d.jpg",i);scenery[i]=load(name);}
 faces[0]=load("face0.png");
 each(i,likeness)if(likeness[i]){
  int f=likeness[i];
  sprintf(name,"face%d.png",f);
  if(f>=countof(faces)||faces[f].p)exit(7);
  faces[f]=load(name);
 }
}
typedef struct {int cx,y,extent;} Crop;
static const Crop framing[countof(faces)]={
 {481,50,566},{390,8,858},{462,0,682},{478,6,722},{454,20,666},
 {430,12,714},{486,0,696},{443,0,668},{440,0,691},
 [16]={539,0,653},{468,0,746},{423,0,740},{401,0,659},{362,128,727},
 {454,0,700},{504,0,767},{476,0,689},{470,0,647},{474,0,660},{529,89,670},
 {442,0,680},{551,40,680},{511,0,685},{493,25,694},
 {484,195,662},{518,49,728},{593,54,704},{697,0,714},
 {361,4,700},{355,75,700},{536,20,680},{373,0,690},{483,56,674},{608,0,730},
 {455,98,680},{431,20,659},{432,65,715},{263,136,705},
 {558,62,720},
 {485,44,680},
 {445,24,753},
 {449,22,672},
 {449,10,691},
 {528,24,721},
 {445,28,701},
 {509,28,716},
 {491,30,725},
 {497,26,711},
 {451,20,724},
 {485,33,713},
 {492,23,685},
 {455,26,674},
 {392,203,680},{432,150,732},{402,110,674},{410,110,670},
 {450,10,731},{510,27,692},{787,142,706},{605,27,695},
 {355,44,702},{485,86,696},{601,132,677},{468,69,711},
 {584,5,711},{502,12,680},{544,7,728},{392,98,657}
};
static U inks(U c,int id,int active,int u,int v){
 int r=c>>16&255,g=c>>8&255,b=c&255;
 int light=(r+2*g+b)/4;
 // Exclude the shadow inside the hood, the clasp and the wooden staff.
 // Coordinates here are source pixels in the 410px mage painting.
 int face=v>=68 && u>=156 && u<242 && u+v>258 && sq((u-202)/45.f)+sq((v-116)/52.f)<1;
 int staff=v>=177&&fabsf(u-(162-(v-196)*.478f))<(v<211?11:6);
 if(!id && !face && !staff && r>=b && r>g){
   float dye=smooth((r-g)/7.f)*(1-smooth((r-105)/65.f));
   if(v>=172&&v<223)dye*=smooth((fabsf(u-(162-(v-196)*.478f))-10)/9);
   r+=dye*(light*.45f-r);g+=dye*(light*1.61f-g);b+=dye*(light*1.59f-b);
 }
 if(id==6&&r<115&&r>g+5){r=light*1.9;g=light*.60;b=light*.60;}
 float shade=active?1.06:.97;
 return rgb(3+r*shade,2+g*shade,4+b*shade);
}
// Two short box passes on a reduced buffer approximate shallow focus.
static void defocus(void){
 enum{D=8,A=W/D,B=H/D};
 static U low[A*B],tmp[A*B];
 for(int y=0;y<B;y++)for(int x=0;x<A;x++){
  int r=0,g=0,b=0;
  for(int j=0;j<D;j+=2)for(int i=0;i<D;i+=2){
   U c=pix[(y*D+j)*W+x*D+i];
   r+=c>>16&255;g+=c>>8&255;b+=c&255;
  }
  low[y*A+x]=rgb(r/16,g/16,b/16);
 }
 for(int n=0;n<2;n++){
  for(int y=0;y<B;y++)for(int x=0;x<A;x++){
   int r=0,g=0,b=0;
   for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++){
    U c=low[(int)clamp(y+j,0,B-1)*A+(int)clamp(x+i,0,A-1)];
    r+=c>>16&255;g+=c>>8&255;b+=c&255;
   }
   tmp[y*A+x]=rgb(r/9,g/9,b/9);
  }
  memcpy(low,tmp,sizeof low);
 }
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
  int u=x/D,v=y/D,x1=u+(u<A-1),p=v*A,q=p+(v<B-1?A:0),k=x%D*32;
  pix[y*W+x]=mix(mix(low[p+u],low[p+x1],k),mix(low[q+u],low[q+x1],k),y%D*32);
 }
}
