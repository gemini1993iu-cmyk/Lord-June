// Keep the first errands in their original save fields. Old characters can
// take the second errand on their very next visit, even from a manual slot.
typedef struct {
 const char *name,*first,*offer,*accept,*report,*after,*reward;
 int pay;
} Favour;
static const Favour errand[4]={
 {"The Fourth Lock","Restore the charter leaf to Orin in the archives.",
  "The leaf fits. Yet one name was scraped away. Four portraits in the high gallery bear the words that open my chest. Wilt thou try them?",
  "I shall read the frames.",
  "A ferry tally! It names my own house among the seven. All these years I thought us strangers to Mondu.",
  "I have set my father's name beside the ferryman's. Come, read the new page whenever thou wilt.",
  "12 gold   /   Ferry tally",12},
 {"The Returning Air","Learn the four notes of the chapel prayer.",
  "That prayer had an answer once. My mother played it on the chapel lute, from the last note to the first. My hands shake now. Wilt thou?",
  "Let me try the strings.",
  "There it is. Her little tune for bringing the boats home. I had quite forgot the sound of it.",
  "When I hear thy step I set a second cup by the fire. Take my blessing with thee.",
  "8 gold   /   Cordials restore 3 health",8},
 {"A Crust for Two","Take Bess's loaf to Captain Brann at the east gate.",
  "My lads shared a loaf? Now there is hope. A hungry soul left half a loaf on the poor board in the King's Hall. See who baked it for me.",
  "I shall look upon the crust.",
  "Two little boots! My boys cut that stamp when their father went to war. They have been baking for the poor after watch.",
  "Thou art kin at this hearth, June. A wedge of cheese is thine for a single gold.",
  "7 gold   /   Half-price kitchen cheese",7},
 {"The Crooked Mile","Take Hobb's pin to Edrin in Aster market.",
  "Edrin sent word the pin holds. Yet three have snapped this month. Compare his spare wheel in Aster with the wain in the lower court.",
  "I shall compare the axles.",
  "A square bore on a round axle. My apprentice used the old gauge. I owe Edrin three pins and an apology.",
  "I keep that square peg above my bench. The next lad who thinks he knows it all shall hear thy tale.",
  "10 gold   /   Commissions cost 3 less",10}
};
enum {LOCK=4,AIR,CRUST,OVEN,HUB,AXLE,GAMEBOARD,SHOE,ROLL};
enum {LUTE_KEYS=920,WRONG_NOTE,RIGHT_NOTE,WRONG_LOCK,OPEN_LOCK,BOARD_WIN,BOARD_LOSS,FOUND_SHOE,FOUND_ROLL};
static int known(int n){return !!(g.lore&(1u<<n));}
static int portraitCount(){return known(0)+known(1)+known(2)+known(3);}
static int extraCount(){return known(LOCK)+known(GAMEBOARD)+known(SHOE)+known(ROLL);}
static int befriended(int k){return (int[]){g.page==3,g.song==2,g.loaf==2,g.pin==2}[k];}
static int fulfilled(int k){
 return (int[]){known(LOCK),known(AIR),known(CRUST)&&known(OVEN),known(HUB)&&known(AXLE)}[k];
}
static int allFriends(){each(i,g.favour)if(g.favour[i]<2)return 0;return 1;}
static const char *favourHint(int k){
 if(!befriended(k))return errand[k].first;
 if(!g.favour[k])return "Thy first errand is done. Visit again to hear a new request.";
 if(g.favour[k]>=2)return known(ROLL)?"The four seals hang over the ford in the high gallery.":"When all four friends trust thee, turn the ferryman's coin in the high gallery.";
 if(fulfilled(k))return "Return to thy friend and give thy report.";
 switch(k){
 case 0:return portraitCount()==4?"Read the carved words in order from west to east. Try the chest in the archives.":"Inspect the four portraits in the high gallery. Read their frames from west to east.";
 case 1:return "At the chapel lute, answer the prayer backwards. The sheet on the altar gives the prayer.";
 case 2:return known(CRUST)?"Match the mark to the stamp on the bread oven in the castle kitchen.":"Find the bread on the west table in the King's Hall.";
 default:return known(HUB)?"Inspect the wain in the east of the lower court.":"Study the loose wheel east of Edrin in Aster.";
 }
}
static Speech favourLines(int k){
 const Favour *a=errand+k;
 if(g.favour[k]>=2)S(k+17,a->after);
 if(!g.favour[k])S(k+17,a->offer,a->accept,"Another time, my friend.");
 if(!fulfilled(k))S(k+17,favourHint(k));
 S(k+17,a->report,"I thank thee for the purse.","Keep half for Mondu.");
}
static void doFavour(int k,int j){
 if(!g.favour[k]){
  if(!j){g.favour[k]=1;sound(15,.33);say((char*)errand[k].name);}
 }else if(g.favour[k]==1&&fulfilled(k)){
  int amount=j?(errand[k].pay+1)/2:errand[k].pay;
  amount=lo(amount,9999-g.gold);
  g.gold+=amount;g.favour[k]=j?3:2;
  char b[128];sprintf(b,"%s    %s    +%d gold",names[k+17],j?"Sworn friend":"Trusted friend",amount);
  sound(39,.41);say(b);
 }
}
static int relicId(int n){
 if(n==FOUND_ROLL)return ROLL;
 if(n==FOUND_SHOE)return SHOE;
 if(n>=BOARD_WIN)return GAMEBOARD;
 if(n>=WRONG_LOCK)return LOCK;
 if(n>=LUTE_KEYS)return AIR;
 return n-READ_RELIC;
}
static void openRelic(int k){
 talk(READ_RELIC+k);speaker=0;
 if(k<4||k==HUB||k==AXLE||k==CRUST||(k==OVEN&&known(CRUST))){
  if(!known(k)){g.lore|=1u<<k;sound(k<4?42+k:47,.27);}
 }
}
static Speech relicLines(int n){
 if(n==READ_RELIC+LOCK&&!known(LOCK)&&portraitCount()==4)
  S(0,"","Bread before the crown.","The crown shall serve.","A bell for every king.");
 if(n==READ_RELIC+AIR&&!known(AIR))S(0,"","Play the answer.","Leave the strings.");
 if(n==READ_RELIC+GAMEBOARD&&!known(GAMEBOARD))S(0,"","Take the gold.","Let the pawn cross.");
 if(n==READ_RELIC+SHOE&&!known(SHOE))S(0,"","Lift the false bottom.","Leave it be.");
 S(0,"");
}
static void relicAction(int n,int j){
 if(n==READ_RELIC+LOCK&&portraitCount()==4&&!known(LOCK)){
  if(!j){g.lore|=1u<<LOCK;dialog=OPEN_LOCK;sound(47,.42);}
  else{dialog=WRONG_LOCK;sound(18,.28);}return;
 }
 if(n==READ_RELIC+AIR&&!known(AIR)&&!j){dialog=LUTE_KEYS;melody=0;return;}
 if(n==READ_RELIC+GAMEBOARD&&!known(GAMEBOARD)){
  if(j){g.lore|=1u<<GAMEBOARD;g.gold=lo(9999,g.gold+4);dialog=BOARD_WIN;sound(39,.3);}
  else dialog=BOARD_LOSS;
  return;
 }
 if(n==READ_RELIC+SHOE&&!known(SHOE)&&!j){
  g.lore|=1u<<SHOE;dialog=FOUND_SHOE;sound(47,.32);return;
 }
 if(n==WRONG_NOTE){openRelic(AIR);return;}
 if(n==WRONG_LOCK){openRelic(LOCK);return;}
 if(n==BOARD_LOSS){openRelic(GAMEBOARD);return;}

 closeTalk();
}
static void luteKey(){
 const int echo[]={DOWN,RIGHT,LEFT,UP};
 each(i,echo)if(key[echo[i]]){
  sound(45-i,.53);
  if(melody!=i){dialog=WRONG_NOTE;since=0;return;}
  if(++melody==4){g.lore|=1u<<AIR;dialog=RIGHT_NOTE;since=0;}
  return;
 }
}
