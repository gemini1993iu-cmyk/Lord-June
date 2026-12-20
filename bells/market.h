// Shop entries are paired with the counters on the southern circuits.
static int gift=-1;
static float received;
static int ware[]={0,1,3,4,2};
static int cost[]={4,14,6,3,9};
static const char *offer[]={"Red cordial   /   Q to drink","Tempered sword   /   stronger blows","Amber mantle   /   faster running","Supper and a bed   /   full health","Oak shield   /   blocks one blow"};
static void takeItem(int item){gift=item;received=2.25f;sound(39,.24);}
static void buy(int i){
 int n=ware[i],price=cost[i];
 if(g.gold<price)say("Too little gold");
 else if(n==0&&g.potion>=3)say("All three vials are full");
 else if(n==4&&g.hp>=g.maxhp)say("Already rested");
 else if(n&&n!=4&&(g.gear&(1<<n)))say("Already equipped");
 else{
  g.gold-=price;
  if(n==0)g.potion++;
  else if(n==4)g.hp=g.maxhp;
  else g.gear|=1<<n;
  takeItem(n);say("Purchase complete");
 }
 closeTalk();
}
static void icon(int id,int x,int y,int size){
 Img a=icons[id];int s=hi(a.w,a.h),w=a.w*size/s,h=a.h*size/s;
 sprite(a,x-w/2,y-h/2,w,h,0,0,a.w,a.h,0,0);
}
