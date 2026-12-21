// The two otherwise unused bytes at the end of the Build 5 record hold
// the pending sack and its bounty. The old slain mask means first victory.
_Static_assert(offsetof(Save,hunted)==544,"Preserve Chapter II records");
typedef struct {float x,y,wait,wind,u,v,shock,dead;int hp,art;float heading,gait,release,chant;int moving;} Minion;
static Minion pack[3];
static int levelAt(int i){return 2+2*i;}
static int packSize(int i){return 1+i/2;}
static int guardHP(int i){return 3+i;}
static const char *species[]={"Pike thief","Chitin hound","Husk","Oathbreaker","Bone archer","Cantor"};
static int ally(int i,int j){
 const int retinue[6][3]={{0},{2},{1,4},{3,5},{2,3,4},{0,4,5}};
 return retinue[i][j];
}
static void startPack(int i){
 memset(pack,0,sizeof pack);
 for(int j=0;j<packSize(i);j++){
  pack[j]=(Minion){.x=(int[]){-63,75,19}[j],.y=(int[]){-98,106,142}[j],
   .wait=1.78f+1.34f*j,.art=ally(i,j),.hp=guardHP(i),.heading=2.25};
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
