// The household investigation is separate from the guild parcel, four friendships
// and the royal writ. Advancement happens only at the chamberlain's desk.
enum { OFFER_WORK=960, REMIND_WORK, WEIGH_PROOF, REPORT_WORK, NEXT_WORK, FREE_TALK, CHECK_SEAL, READ_PROOF, AT_PORTCULLIS };
typedef struct {
 const char *title,*brief; int witness,proof;
 const char *clue,*question,*a,*b,*result[2];
} Warrant;
static const Warrant warrants[]={
 {"An extra bowl","Every night the kitchen sends up one bowl too many. Find Bess and learn who eats it.",19,0,0,
 "It goes to the porter. He's worked two watches since his wife fell ill. Will you put his name in the book?",
 "Charge it to my wage.","Put him on the night roll.",
 {"I put your coin back. A hungry man guarding our door is the Crown's debt.","His name is there already. Look. The clerk marked him buried three days ago."}},
 {"The black heel","Maid Adra found soot on the kitchen linen. Look into the hearth before you speak to her.",99,92,
 "The ash holds a boot print. The left heel is split. A thread of white linen has caught on the grate.",
 "My brother mended that heel. They made me wash his shroud, but they never let me see him. Whose boots came through here?",
 "Let me take a print in wax.","Wrap the cloth. Spare her the print.",
 {"The heel fits a boot in the forge. Take my seal. The smith will let you in.","She brought me the wax herself. The forge is open to you now."}},
 {"Iron for a coffin","At the forge, read the order beside the grindstone. Then ask Hobb what he made for the porter.",20,49,
 "Eight nails for a pauper's coffin. Eight more on the next line. Both orders bear the same name.",
 "I drove the first eight home myself. I heard him coughing in there. I tore them out with my teeth.",
 "Keep the lid under lock.","Take the lid to his sister.",
 {"I had the joiner look. Hobb saved a man the Crown had already buried.","Adra knew the wood. It came from the door of her old home."}},
 {"An absent watch","Ask Tarn on the Crown landing who stood the night watch. A man cannot lie in his grave and earn a wage.",100,0,0,
 "I saw him take his post. I swear it. But when I asked his name he gave me mine.",
 "Pair each guard with a friend.","Change the watchword every hour.",
 {"Two by two, then. I grant you the chapel key. Find out who sang.","We changed it twice. He knew both words. The chapel is open to you."}},
 {"The fifth note","Someone sang in a dead woman's voice. Read the music by the altar, then see Sister Linnet.",18,30,
 "Four notes in brown ink. A fifth has been pressed into the page with a wet thumb. Under it, a single word. Home.",
 "Our prayer ends in silence. Last night something sang into that silence. I knew my mother's voice.",
 "Let the choir rest tonight.","Have them sing with the doors open.",
 {"We kept silence. The sound came up through the stone.","The people heard their own kin sing back. All from below."}},
 {"Wet linen","Find Maid Anet on the Crown landing. Bring word of the sheets she hung above the chapel.",101,0,0,
 "I hung six dry sheets there. This morning each dripped river water. Look at the little fish in the hem.",
 "Take the fish to the steward.","Set it free. Keep the wet thread.",
 {"A silver fry from the ford. The steward awaits you in the high gallery.","The steward knew the weed on that thread. Show your seal at the gallery stair."}},
 {"A faceless man","Read the brass plate in the high gallery. Ask Steward Morley whose face was taken from the wall.",25,29,
 "The plate honours the man who held the ford. Four screws hold it fast. Behind it lies a scrap of a child's drawing.",
 "The painter did his best. Each day the sitter forgot a little more of his face. I have his last sketch here.",
 "Give it to his children.","Hang it beside the plate.",
 {"His children knew the scar. Their father wore the porter's coat.","By dusk a dozen folk had named him. Every one gave a different name."}},
 {"The night key","Inspect the royal coach below. Ask Guard Vasren in the lower court who rode home in it.",98,94,
 "The wheels carry dry dust. The cushions are soaked through. A little brass key lies under the seat.",
 "The coach never left the court. I heard a cough. When I opened the door, a sick man fell into my arms.",
 "Keep the key with the guard.","Try it in the sick man's lock.",
 {"The surgeon asked for that key this morning. You have leave to enter the infirmary.","It turned in the ward door. You have leave to visit the sick."}},
 {"Borrowed breath","In the infirmary, look at the cot beside the cabinet. Ask Maid Sela about the man who lay there.",103,55,
 "The pillow is still warm. The patient has sewn a name into the seam. Each stitch is a different hand.",
 "He begged me to keep talking. Whenever I stopped, he forgot how to breathe. I have sung all night.",
 "Send a choir to sit with him.","Send his family to his side.",
 {"The singers took turns till dawn. He woke and asked for his boots.","When Adra took his hand he breathed on his own. Then he asked for a pair of boots."}},
 {"Two wages","Ask Roen in the gallery who draws the porter's second wage. Mind who hears the answer.",102,0,0,
 "His pay goes to a widow in Mondu. His wife in Aster draws it too. Both women sent the same wedding ring.",
 "Honour both claims.","Hold the extra pay as evidence.",
 {"I shall pay both out of my purse. You may search the royal archives.","I sealed the coin with the rings. You have earned a key to the archives."}},
 {"A scratched line","Read the register in the archives and ask Master Orin who changed it.",17,48,
 "Under a scraped line the paper is thin as glass. Held to a lamp, the old letters spell out a toll for crossing the ford.",
 "A copper for each hoof. A memory for each man. The last clerk tried to scrape the price away.",
 "Copy the true price for the market.","Seal the page for the King.",
 {"A carter read your copy. He knows where the coins went.","A carter has sent a petition with that very seal."}},
 {"The ferryman's due","In Aster market, find Edrin by the last cart. Learn what he carried from the ford.",21,0,0,
 "A sack of coppers. They rattled like bones. Then I found teeth among them. Would you have driven on?",
 "I'll take the sack off your hands.","Keep it under guard at the gate.",
 {"Every tooth is sound. Some poor soul gave up the very memory of pain.","The guards found a child's tooth. The boy who lost it still has it in his mouth."}},
 {"Where the water runs","Taste the fountain water in Aster. Ask Sabine beside the stalls what the children sing there.",24,50,
 "The water tastes of pennies. A small voice under the rim counts cattle. At twelve the voice starts over.",
 "Twelve to the hill and eleven come down. One sold his soul and the buyer wore a crown. The children taught me that.",
 "Write down the verse.","Ask her to sing it at court.",
 {"Our porter wept when I read it. He remembered a field and a broken fence.","When she sang, the stone gave back a hundred stolen voices."}},
 {"A road with no tracks","Visit Captain Brann at the east gate. Find out how many cattle passed him last night.",22,0,0,
 "I heard a herd cross the road. The dust lay smooth. Then a woman walked out of the wood with her shoes torn through.",
 "Give her my place by the fire.","Put a watch on the wood.",
 {"She slept a full hour. When she woke she asked for a tracker.","The watch found her tracks. They start in the middle of the road."}},
 {"His own name","Maid Ivara keeps the linen in the high gallery. Find the porter's name on his coat before I send you to the King.",104,0,0,
 "Under the collar. See? His mother stitched it there when he was small. Loran. Shall I tell him before the King hears?",
 "Let him hear his name first.","Take the coat to the throne.",
 {"He said it back. Loran. For a moment the spirits fell silent. The west hall is open to you.","I brought him the coat. He remembered the road to Mondu. The King will hear you in the west hall."}}
};
_Static_assert(countof(warrants)==15,"one seal per household warrant");
static int needSeal(int z){
 return z==9?2:z==7?4:z==5?6:z==24?8:z==6?10:z==0?15:0;
}
static int rankOf(const Save *s){return s->mission||s->guard?15:s->jobs;}
static int palaceAllowed(const Save *s,int z){
 if(z==28)z=6;
 if(z==29)z=9;
 if(z==13)return s->leave;
 if(z==8||z==12)return s->leave&&(s->duty||rankOf(s));
 return !needSeal(z)||(s->leave&&rankOf(s)>=needSeal(z));
}
static const char *clearance(int r){
 switch(r){
 case 2:return "You have leave to enter the castle forge.";
 case 4:return "You have leave to enter the chapel.";
 case 6:return "You have leave to enter the high gallery.";
 case 8:return "You have leave to enter the infirmary.";
 case 10:return "You have leave to enter the archives.";
 case 15:return "The King grants you an audience in his hall.";
 default:return NULL;
 }
}
static int workTarget(){
 if(rankOf(&g)>=15)return 0;
 Warrant w=warrants[g.jobs];
 return g.duty==1?(w.proof?w.proof:w.witness):g.duty==3?w.witness:CHAMBERLAIN;
}
static const char *jobGoal(const Save *s){
 if(!s->leave)return s->watch?"Present Perrin's writ at the castle gate in western Aster.":"Speak to Perrin at the Brass Hart.";
 static char b[180];int r=rankOf(s);
 if(r==15)return "Audience granted    /    Crown landing, west door";
 Warrant w=warrants[r];int id=s->duty==1&&w.proof?w.proof:w.witness;
 if(!s->duty||s->duty==2)
  snprintf(b,sizeof b,"%s the chamberlain in the lower court",s->duty?"Report to":"Find");
 else snprintf(b,sizeof b,"%s    /    %s",obj[id].label,places[obj[id].z]);
 return b;
}
static int deniedRoom;
static const char *houseTalk[]={
 "A man can lose a key. Try losing the memory of the door. That is what the King fears.",
 "Take the broad stair for the Crown landing. Forge to the right, kitchen to the left.",
 "My brother is in the sickroom. His apron still hangs here. When he remembers me, I want him to remember this place too.",
 "I know every face that walks this stair. It's the faces I see twice that trouble me.",
 "The chapel lies east. I light the lamps there before I go to bed. No one should wake in the dark.",
 "The sick sleep west of here. The books lie east. I keep a quiet watch over both.",
 "At night I count their breaths. They count mine too. It helps us all.",
 "Every coat bears a name under the collar. You'd be surprised how often a man has to look."
};
static Speech workLine(int n){
 static char b[380];Warrant w=warrants[g.jobs<15?g.jobs:14];
 switch(n){
 case AT_PORTCULLIS:
  if(!g.watch)S(98,"The keep is shut. Come back with a writ from the household.");
  S(98,"Perrin sent you? Let me see his writ. It admits you to the lower court alone. Veyran grants leave for the rooms beyond.","Present the writ.","Step back.");
 case OFFER_WORK:S(CHAMBERLAIN,g.jobs?w.brief:"Take this warrant and you may use the kitchen and the Crown stair. Bess sends up a bowl too many each night. Learn who eats it.","I'll take the work.","Give me a little time.");
 case REMIND_WORK:S(CHAMBERLAIN,w.brief);
 case READ_PROOF:S(0,w.clue?w.clue:w.brief);
 case WEIGH_PROOF:S(w.witness,w.question,w.a,w.b);
 case REPORT_WORK:S(CHAMBERLAIN,w.result[g.judgements>>g.jobs&1],"Set my seal in the book.","I'll come back to sign.");
 case NEXT_WORK:
  if(rankOf(&g)==15){
   int open=0;for(int i=0;i<15;i++)open+=!(g.judgements>>i&1);
   S(CHAMBERLAIN,open>=8?"The household trusts you, June. So do I. Go up one flight and take the west door. The King awaits you.":"You kept the Crown's counsel. Now speak freely before the King. One flight up, through the west door.");
  }
  S(CHAMBERLAIN,w.brief,"I'll take the next warrant.","That will do for now.");
 case CHECK_SEAL:
  snprintf(b,sizeof b,"%s is closed to you. You need the chamberlain's leave. Speak to Veyran in the lower court.",places[deniedRoom]);
  S(speaker,b);
 default:S(speaker,houseTalk[speaker-CHAMBERLAIN]);
 }
}
static void courtTalk(int n,int id){talk(n);speaker=id;}
static void refuse(int z){deniedRoom=z;courtTalk(CHECK_SEAL,z==9?98:z==24||z==6?102:100);}
static int serve(int id){
 if(id==CHAMBERLAIN){
  courtTalk(rankOf(&g)==15?(g.mission?FREE_TALK:NEXT_WORK):g.duty==2?REPORT_WORK:g.duty?REMIND_WORK:OFFER_WORK,id);return 1;
 }
 if(id>0&&id==workTarget()){
  int read=g.duty==1&&warrants[g.jobs].proof;
  courtTalk(read?READ_PROOF:WEIGH_PROOF,read?0:id);return 1;
 }
 if(id>=CHAMBERLAIN){courtTalk(FREE_TALK,id);return 1;}
 return 0;
}
static void signWork(int n,int j){
 if(n==AT_PORTCULLIS){
  closeTalk();
  if(!j&&g.watch&&g.zone==10&&g.x<62&&fabsf(g.y-323)<183){
   g.leave=1;zone(13,448,361,0);sound(96,.29);say("Vasren grants entry to the lower court.");
  }
  return;
 }
 if(g.jobs<15){
  if((n==OFFER_WORK||n==NEXT_WORK)&&!g.duty&&!j){g.duty=1;sound(15,.38);if(!g.jobs)say("Leave granted for the kitchen and Crown stair.");}
  if(n==READ_PROOF&&g.duty==1)g.duty=3;
  if(n==WEIGH_PROOF&&(g.duty==1||g.duty==3)){
   g.judgements|=j<<g.jobs;g.duty=2;
  }
  if(n==REPORT_WORK&&g.duty==2&&!j){
   int pay=3+g.jobs/5+(g.judgements>>g.jobs&1);
   g.copper=lo(9999,g.copper+pay);g.jobs++;g.duty=0;
   if(clearance(g.jobs))say(clearance(g.jobs));
   dialog=NEXT_WORK;sound(39,.47);save(1);return;
  }
 }
 closeTalk();
}
