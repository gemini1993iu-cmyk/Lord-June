// Same coordinates and atlas cells as pipeline/keep.py and pipeline/hollows.py.
// The plinths are a separate set of interactions, never extra payable finds.
static const Trace stonesOfMelior[]={
 {10,730,487,"Iven of the Ford","The ferryman   /   West of the spring",
  "Iven took seven strangers across the flood while King Oren waited on the bank. Their children paid for this fountain. They left his face blank so each family could remember him as they last saw him."},
 {10,922,487,"Dame Nerys","Keeper of the leat   /   East of the spring",
  "The river fell so low that the mill wheel stopped. Nerys paid the diggers from her own purse. The first water through the new channel turned the wheel. The last little stream still feeds this spring."},
 {30,254,178,"Senna's gauge","The west flood mark   /   Millers' guild",
  "Senna listened at the west gate until she heard her husband calling from the pipes. She marked the height of the water with her knife. When it rises to the nick, the millers still send the night watch below."},
 {30,386,178,"Olan's gauge","The east flood mark   /   Ferrymen's guild",
  "Olan went down on a rope to clear the east gate. When his mates hauled him back, he knew every knot in the line and none of their names. They cut his name here and made him read it every morning."},
 {33,99,170,"Ser Cael","The first watch   /   Keeper of the rope",
  "Cael bound the first bell rope to his wrist. When he fell asleep the tide woke him. The dents in his gauntlet match the links of the chain. His oath was for one night. He stood here for nineteen years."},
 {33,541,170,"Dame Anwen","The second watch   /   Keeper of names",
  "Anwen wrote down the name of every soul who gave a word to the bell. When Talven ordered her to strike out the unwilling, she stitched the list into her coat. The hem of this stone coat bears their initials."},
 {33,140,304,"Ser Ruan","The third watch   /   Breaker of the law",
  "Ruan cut the rope when he heard his little girl begging to come home. A boat broke on the rocks that night. The people of the ford put up his statue. The widows turned it away from the water."},
 {33,500,304,"Dame Esme","The last watch   /   Bearer of the thread",
  "Esme made five loops of white cord. At each change of watch she slipped hers off and held it out. A fresh hand had to take it freely. The chest beside her keeps the cords she made."},
 {33,168,363,"The Tongue Eater","A warning in stone   /   The bell founders",
  "The founders gave the beast the face of a man who bought voices for the Crown. They put it here to catch the eye of anyone leaving with a purse of silver. Look beneath its claws. Each coin has a mouth."}
};
enum {FIRST_STONE=54,MARK_COUNT=FIRST_STONE+countof(stonesOfMelior)};
static int carving;
static void stonePanel(){
 const Trace *a=&stonesOfMelior[carving];
 int cell=carving<2?0:carving<4?3:carving==8?2:1;
 ribbon(86,77,980,495,245);
 title(0,576,120,places[a->z],GOLD);
 rule(576,155,416);
 glow(268,318,143,0x3e9f96,86);
 oval(270,422,92,16,0x080c18,151);
 sprite(stones,148,203,240,240,cell*80,0,80,80,0,0);
 text(3,440,218,a->title,MILK);
 text(0,442,264,a->hint,GOLD);
 wrap(1,442,319,a->story,562,31,CREAM,1);
 rule(576,486,416);
 title(0,576,530,"E    Leave the inscription",MINT);
}
