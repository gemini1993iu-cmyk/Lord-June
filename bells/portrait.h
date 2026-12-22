// The framing is given as head centre, top, crop height in thousandths of the source.
// Portraits are generic unit paintings. The ink and cloth palette are applied at draw time.
static Img faces[27];
// The Orin and Linnet cut-outs have a soft white glow and sparkles painted
// around them. portrait() draws each pixel solid or not at all, so the glow became
// a hard white patch and the sparkles became speckle. Drop the translucent white,
// then erase the tiny islands that remain.
static void despeckle(Img a,int smallest){
 int n=a.w*a.h,*queue=malloc(n*sizeof *queue);byte *seen=calloc(n,1);
 if(!queue||!seen)exit(2);
 for(int i=0;i<n;i++){
  U c=a.p[i];
  int r=c>>16&255,g=c>>8&255,b=c&255;
  if((c>>24)<250&&r>215&&g>215&&b>215)a.p[i]=0;
 }
 for(int s=0;s<n;s++){
  if(seen[s]||(a.p[s]>>24)<122)continue;
  int head=0,tail=1;queue[0]=s;seen[s]=1;
  while(head<tail){
   int c=queue[head++],x=c%a.w,y=c/a.w;
   for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++){
    int u=x+i,v=y+j;
    if(u<0||v<0||u>=a.w||v>=a.h)continue;
    int d=v*a.w+u;
    if(!seen[d]&&(a.p[d]>>24)>=122){seen[d]=1;queue[tail++]=d;}
   }
  }
  if(tail<smallest)for(int i=0;i<tail;i++)a.p[queue[i]]=0;
 }
 free(queue);free(seen);
}
static void loadPortraits(void){
 char name[32];
 each(i,faces)if(i<=8||i>=16){
  sprintf(name,"face%d.png",i);
  faces[i]=load(name);
 }
 despeckle(faces[17],25);despeckle(faces[18],25);
}
typedef struct {int cx,y,extent;} Crop;
static const Crop framing[]={
 {481,50,566},{390,8,858},{462,0,682},{478,6,722},{454,20,666},
 {430,12,714},{486,0,696},{443,0,668},{440,0,691},
 [16]={539,0,653},{468,0,746},{423,0,740},{401,0,659},{362,128,727},
 {454,0,700},{504,0,767},{476,0,689},{470,0,647},{474,0,660},{529,89,670}
};
static U inks(U c,int id,int active,int u,int v){
 int r=c>>16&255,g=c>>8&255,b=c&255;
 int light=(r+2*g+b)/4;
 // Exclude the shadow inside the hood, the clasp and the wooden staff.
 // Coordinates here are source pixels in the 410px mage painting.
 int face=v>=68 && u>=156 && u<242 && u+v>258 && sq((u-202)/45.f)+sq((v-116)/52.f)<1;
 int staff=v>=177&&fabsf(u-(162-(v-196)*.478f))<(v<211?11:6);
 if(!id && !face && !staff && r<128 && r>b && r-g>3){
   r=light*.45;g=light*1.61;b=light*1.59;
 }
 if(id==6&&r<115&&r>g+5){r=light*1.9;g=light*.60;b=light*.60;}
 float shade=active?1.06:.97;
 return rgb(6+((int)(r*shade)&~7),3+((int)(g*shade)&~7),9+((int)(b*shade)&~7));
}
static void portrait(int id,int right,int active){
 Img a=faces[id];if(!a.p)return;
 Crop c=framing[id];
 int height=right?388:(id==4||id==16||id==24)?402:434;
 int middle=right?W-159:id==1?115:148;
 int top=H-height+(active?0:6)+2*(int)roundf(sinf(now*2.1+id));
 float scale=c.extent*.001f*a.h/height;
 for(int j=0;j<height;j+=2){
  int v=c.y*.001f*a.h+j*scale;
  if(v>=a.h)break;
  for(int i=right?middle-W:-middle;i<(right?middle:W-middle);i+=2){
   int u=c.cx*.001f*a.w+i*scale;
   if((unsigned)u>=a.w)continue;
   U src=a.p[v*a.w+u];
   if((src>>24)<122)continue;
   rect(middle+(right?-i:i),top+j,2,2,inks(src,id,active,u,v));
  }
 }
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
