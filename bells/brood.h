// The two otherwise unused bytes at the end of the Build 5 record hold
// the pending sack and its bounty. The old slain mask means first victory.
_Static_assert(sizeof(Save)==544,"Preserve Chapter II records");
typedef struct {float x,y,wait,wind,u,v,shock,dead;int hp,art;} Minion;
static Minion pack[3];
static int levelAt(int i){return 2+2*i;}
static int packSize(int i){return 1+i/2;}
static int guardHP(int i){return 3+i;}
static const char *broodName[]={"Fledgling","Spiderling","Leech","Briar bud","Stone shard","Wyrmling"};
static void startPack(int i){
 memset(pack,0,sizeof pack);
 for(int j=0;j<packSize(i);j++){
  pack[j]=(Minion){.x=(int[]){-88,123,62}[j],.y=(int[]){-97,73,129}[j],
   .wait=1.78f+1.34f*j,.art=i,.hp=guardHP(i)};
 }
}
static int spoilsAt(int i){return (int[]){RUBY,BUCKLER,LONGBOW,JADE,PLATE,GLAIVE}[i];}
static void takeSpoils(int i){
 if(g.spoils!=i+1)return;
 int id=spoilsAt(i),duplicate=owns(id),coins=g.bounty+4+i+(duplicate?item(id).cost:0);
 int potion=g.potion<3;
 g.gold=lo(9999,g.gold+coins);g.potion+=potion;
 g.owned|=1u<<id;
 g.spoils=g.bounty=0;
 snprintf(toast,sizeof toast,"+%d gold%s%s%s",coins,potion?"    Cordial":"",duplicate?"":"    ",duplicate?"":item(id).name);
 notice=3.4;sound(39,.34);save(1);
}
