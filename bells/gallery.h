// The same LPC panel appears on the gallery wall and in the viewing light.
typedef struct {const char *name,*epithet,*life,*word;} Sitter;
static const Sitter sitters[]={
 {"King Oren","THE KING OF THE FORD",
 "Oren came to the flood with a crown and no boat. A ferryman took seven strangers across before he came for the King. Oren waited his turn. The seven built Mondu on the far bank.","BREAD"},
 {"Queen Yseld","THE QUEEN OF THE LOAVES",
 "Each year the seven sent a loaf apiece to court. Yseld set an eighth place for the man who held the line. When the lords laughed, she rose and served the empty chair herself.","BEFORE"},
 {"Dame Nerys","THE KNIGHT OF THE LEAT",
 "The Crown bade Nerys guard the mint. She spent her pay cutting a channel to the mill instead. When drought came, Aster ground grain for three towns. Her sword still hangs above the sluice.","THE"},
 {"King Talven","THE KING OF THE BELLS",
 "Talven heard a bell beneath the well at Mondu. Down he went, torch in hand. By dawn he had found the old cattle road. He sealed it, and ordered every herder to count the bells at dusk.","CROWN"}
};
static const char *relicBody(int n){
 switch(n){
 case WRONG_NOTE:return "One string hums alone. Try the prayer from the end back to the beginning.";
 case WRONG_LOCK:return "The wards catch. Read the four frames from the west door towards the archives.";
 case BOARD_LOSS:return "The King takes the coin. The river takes the pawn. A small voice beneath the board cries, 'Again!'";
 case FOUND_ROLL:return "The coin fits a notch in the frame. Four seals part. Under the paint the ferryman stands with seven travellers. His name is Iven. The four households have put twenty gold aside for thee.";
 }
 switch(relicId(n)){
 case LOCK:return known(LOCK)?"Four wards fall. The ferry tally names seven households. A salt stain hides the eighth name, but the seal of Orin's house is clear.":portraitCount()<4?"Four brass locks, each in the shape of a picture frame. A line is cut in the lid. 'Read the four faces in the high gallery, from west to east.'":"Four locks. Four words. Which oath did the royal household swear?";
 case AIR:return known(AIR)?"As the fourth note fades, a string across the room answers it. For a moment the chapel sounds like a boat rocking at the quay.":"Under the strings, a hand has cut four signs. The prayer goes out with the tide. Play it backwards to bring the boats home.";
 case CRUST:return "Half a loaf, cool and fresh. In the crust are two little boot prints, side by side. The baker's stamp should hang by the kitchen oven.";
 case OVEN:return known(CRUST)?"Two boots cut in pear wood. A boy has carved BRANN on one heel and HUGH on the other. The stamp fits the loaf.":"A little pear-wood stamp hangs by the oven. A scrap of crust might tell what mark it leaves.";
 case HUB:return "The hole is square. Someone filed the corners bright where the wheel rattled. A broken pin still lies inside the hub.";
 case AXLE:return "The King's barrels ride on a round axle. A brass gauge hangs from the shaft. Even the smallest square peg would rock in it.";
 case GAMEBOARD:return known(GAMEBOARD)?"The pawn reaches the far bank. The King tips over and four gold roll from his hollow crown. Under his feet, a tiny ferry.":"One turn remains. A pawn stands at the ford. The King offers a gold piece to leave it there.";
 case SHOE:return known(SHOE)?"A golden shoe, too small for any king. A sprig of thyme is stuck to the heel. Perhaps Sabine's song was true after all.":"The chest smells of sea salt. A little heel taps beneath the boards, keeping time with a tavern tune.";
 default:return "";
 }
}
static void showRelic(){
 int k=relicId(dialog);
 defocus();box(0,0,W,H,0x070d18,186);
 if(k<4){
  const Sitter *a=sitters+k;
  // Paired gilt rules echo the carved rails on the gallery wall.
  for(int y=80;y<556;y++)box(112,y,928,1,0x21161b,235-abs(310-y)/5);
  for(int q=0;q<2;q++){
   int y=q?555:80;
   rect(112,y,928,1,0xab8054);rect(112,y+(q?-5:5),928,1,0x79502d);
   for(int x=112;x<1050;x+=928)diamond(x,y,6,GOLD);
  }
  glow(298,298,240,0xc2682c,104);
  showArt(relic[k],298,301,relic[k].h*7);
  const char *number[]={"I","II","III","IV"};
  title(18,298,506,number[k],GOLD);
  text(17,466,142,a->epithet,GOLD);
  litText(15,465,192,a->name);
  rect(466,231,509,1,0x976643);diamond(466,231,4,GOLD);
  wrap(16,466,272,a->life,516,30,CREAM,1);
  text(17,466,473,"Carved into the frame",SILVER);
  text(18,466,510,a->word,GOLD);
  char count[80];sprintf(count,"High Gallery     /     %d of 4 portraits read          E    Close",portraitCount());
  title(16,576,596,count,CREAM);return;
 }
 const char *names[]={"The four locks","The chapel lute","The poor board","The baker's stamp","Edrin's wheel","The court wain","The King's game","A sailor's chest","The eighth traveller"};
 glow(576,208,242,0xf49a41,78);
 showArt(relic[k],576,198,k==ROLL?414:k==AXLE?340:221);
 title(10,576,351,names[k-4],GOLD);
 if(dialog==LUTE_KEYS){
  title(16,576,405,"Play the prayer backwards",MILK);
  for(int i=0;i<4;i++){
   int x=390+i*125;diamond(x,463,i<melody?10:6,i<melody?MINT:GOLD);
   center(16,x,502,((char*[]){"Up","Left","Right","Down"})[i],MILK);
  }
  center(17,576,584,"Esc    Leave the lute",SILVER);return;
 }
 wrap(16,221,399,relicBody(dialog),710,29,CREAM,1);
 if(dialog==WRONG_LOCK||dialog==WRONG_NOTE||dialog==BOARD_LOSS)title(1,576,585,"E    Try again       Esc    Leave",GOLD);
 else replies(lines(dialog));
}
