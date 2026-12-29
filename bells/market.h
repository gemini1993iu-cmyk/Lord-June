// Shop entries are paired with the counters on the southern circuits.
static int gift=-1;

static int ware[]={0,1,3,4,2};
static int cost[]={4,14,6,3,9};
static const char *offer[]={"Red cordial   /   Q to drink","Tempered sword   /   stronger blows","Amber mantle   /   faster running","Hot supper   /   full health","Oak shield   /   hold F to block"};
static int retailPrice(int i){return dialog>=42?((int[]){3,0,5,2,0})[i]:cost[i];}
static void takeItem(int item){gift=item;received=2.25f;sound(39,.24);}
static void buy(int i){
 int n=ware[i],price=retailPrice(i);
 if(g.copper<price)say("Too little coin");
 else if(n==0&&g.potion>=3)say("All three vials are full");
 else if(n==4&&g.hp>=g.maxhp)say("Already rested");
 else if(n&&n!=4&&((g.gear|g.stowed)&(1<<n)))say("Already in your keeping");
 else{
  g.copper-=price;
  if(n==0)g.potion++;
  else if(n==4)g.hp=g.maxhp;
  else grantKit(n==1?OLDSTEEL:n==2?OAK:MANTLE,1);
  takeItem(n);say("Purchase complete");
 }
 closeTalk();
}
static void icon(int id,int x,int y,int size){
 Img a=icons[id];int s=hi(a.w,a.h),w=a.w*size/s,h=a.h*size/s;
 sprite(a,x-w/2,y-h/2,w,h,0,0,a.w,a.h,0,0);
}
