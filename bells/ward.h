// Feet follow a measured segment of walkable floor. The other two
// resting views let a speaker turn to June without walking off the route.
enum {WARD_TALK=984};
typedef struct {int z,x,y,dx,dy;} Walk;
static const Walk rounds[]={
{0,296,339,112,0},
{0,259,249,112,0},
{1,486,317,112,0},
{1,251,325,112,0},
{2,271,762,112,0},
{2,704,761,112,0},
{2,466,787,112,0},
{2,986,787,112,0},
{2,306,287,112,0},
{2,339,453,0,112},
{5,429,268,112,0},
{5,711,293,112,0},
{6,246,343,112,0},
{6,468,196,112,0},
{7,263,375,112,0},
{7,254,306,112,0},
{8,326,321,112,0},
{8,523,204,112,0},
{9,210,327,112,0},
{10,1055,724,112,0},
{10,264,763,112,0},
{10,614,753,112,0},
{10,1451,758,112,0},
{10,1049,533,112,0},
{10,317,344,112,0},
{10,872,344,112,0},
{11,442,338,112,0},
{11,731,270,0,112},
{12,349,283,112,0},
{12,117,324,112,0},
{13,683,232,112,0},
{13,169,237,112,0},
{14,239,317,112,0},
{15,275,315,112,0},
{16,82,241,112,0},
{17,284,317,112,0},
{18,299,292,112,0},
{19,247,317,112,0},
{20,282,312,112,0},
{21,237,296,112,0},
{22,252,313,112,0},
{23,238,317,112,0},
};
typedef struct {int face;const char *name,*trade,*line,*answer;} Neighbour;
static const Neighbour ward[]={
 {45,"Odran","Door warden","See the short nail in the King's chair? The prince scratched his height there. That was my grandfather's watch.","Ours went up the doorpost. The last cut says 'Pip, six'. After that Mum let the ivy grow."},
 {74,"Mavren","Purse keeper","I count out a penny for each man on the night watch. At dawn the coins are under the tongues of the hanged.","You still put your seal to that book? God help us, so would I. I owe three weeks' rent."},
 {46,"Harl","River guide","The guild buys teeth across the Reach. If a hand breaks the water, leave it. The last man they pulled out had no wrists.","A gold band on a black cord... If you see one, Harl, take hold of my belt."},
 {34,"Sela","Road mender","Every mile I dig up another boot. Always the left one. The men at the gate have stopped asking me what's in them.","I'm sorry. I was about to ask the same damn thing."},
 {8,"Baro","Dairyman","Brindle used to kick the pail if I sang. I keep starting the song to hear it hit the boards.","Mara told me about that cow. I wish I could bring her back."},
 {24,"Marel","Hide cutter","I turned down a hide this morning. It had my husband's tattoo on the shoulder. I did the ink myself.","Sit with me a moment. Do you want me to fetch someone?"},
 {47,"Varik","Ditch digger","There's blood in the clay a foot down. My spade comes up warm, even when the ground is hard with frost.","I had that dirt on my hands when I ate. Oh, Omnia."},
 {51,"Rolan","Herdsman","Edric bought a dozen lengths of rope. Told me he meant to put up a swing for his girl.","A dozen? How far did you mean to swing her?"},
 {33,"Yara","Midwife","A woman came to bed last night. Before the babe could draw breath, a man at the well called out its name.","My mother never spoke mine outdoors. I thought it was an old wives' tale."},
 {57,"Joren","Drover","I took their money. I opened the byre. All they said was the cows would walk away on their own.","Then give it to the families. Go and tell each one what you just told me."},
 {54,"Korven","Household guard","The man in the last frame used to have a boy on his knee. We watched him climb down out of the paint.","Gods. How long have you been standing here alone?"},
 {70,"Arda","Restorer","I clean the soot from these faces. Last week the Queen winked. This week she's been crying tar.","Leave a little soot over her eyes. Give her a night off."},
 {35,"Senrik","Keeper of wills","A widow may claim a man's wages upon his death. But if his soul still serves the Crown, is he dead?","Give her the bloody money. Let the Crown come here and argue."},
 {48,"Enya","Copyist","One line in every ten must be scraped away. A mother came to me today with the missing line sewn in her sleeve.","I can stand by the door while you put it back."},
 {41,"Iria","Washer of the dead","There's a trick to keeping the eyes shut. You tell them the name of somebody who made it home.","Does it matter if it's true? I could use a name myself."},
 {49,"Morven","Lamp keeper","The rope tugs twice at midnight. I let go once. A man dropped through the rafters with a lamp burning in his chest.","Let me take the weight a while. Your hands are bleeding."},
 {19,"Vena","Scullion","The cook says I must save the fat for candles. I found a wedding ring when I strained it.","Don't light another one. Damn it, I've had one burning by my bed."},
 {59,"Orek","Salt boy","They sent us meat in a coffin. Cost less than a barrel. Funny what a man can get used to.","I was hungry when I came in here."},
 {60,"Tovan","Chain maker","A man asked for irons lined with wool. Said he couldn't bear to wake his wife while he put them on.","Tell me you turned him away. Tell me where he lives."},
 {58,"Dran","Lighterman","Under the quay there's a second set of steps. My brother drowned there. Something still tries his whistle. It gets the last note wrong.","Torven used to put a finger to his front tooth for that note. Here, give me room. I'll sit with you."},
 {71,"Ilva","Vinegar seller","I wash the ferry money in vinegar. Some mornings, when I tip it out, I find a row of tiny teeth.","Here. Take the whole purse. I don't want change."},
 {68,"Askel","Lamp lighter","The last lamp stays on the bank. That's where we stop. My wife crossed last winter. I stood there till the oil ran out.","I remember. You had both hands round the glass. I thought you were cold."},
 {29,"Nara","Seamstress","The levy pays double for shrouds with pockets. A dead man must carry his own papers to the ford.","Two pockets on mine, then. I lose every scrap of paper I'm given."},
 {73,"Lorik","Tax clerk","A ferryman's widow brought me a sack of wet copper. It was still warm from the mouths she took it from.","How much did you leave her? No, look me in the eye."},
 {53,"Dalen","Porter","The last cask begged me to set it down. I told myself it was just the slop of the beer.","I know that lie. I told it to myself all the way up from the river."},
 {65,"Mira","Runner","I take letters across the ford. The ones that come back always say the same thing. Please stop praying for me.","Mira... was there one for me? It would be in a hunter's hand. Big crooked T."},
 {55,"Anrik","Toll guard","I put my own brother out this gate at dusk. At dawn he was on the wall, sewn into a sack of salt.","I'm sorry. What was his name? I'll say it when I cross."},
 {56,"Sovan","Gate watch","We make them wait between knocks. Sometimes you hear nails splitting on the other side.","Two up high, one down low. I used to stand on a stool and knock back."},
 {42,"Neris","Lady of the stairs","He keeps a place laid for the prince. The boy's teeth have fallen out a dozen times. Each set goes in a little box.","I had a little box like that. One set was enough."},
 {50,"Olin","Petitioner","Let an old man past. I have come to beg the King to let my son finish dying.","I can't promise he'll listen. I'll remember your words when I stand before him."},
 {63,"Hadrik","Relief guard","Three men left on my watch. I know because I searched them. The book says four and the fourth signed with my hand.","Keep that page. If you go missing I'll need it."},
 {31,"Risa","Linen maid","I change the bed in the cold room. Each morning there's an old man's shape beside the little one.","I think I know why the King can't sleep."},
 {66,"Dara","Herb wife","This root will keep you awake for three days. On the fourth you'll see the worst thing you ever did.","I've no need of a root for that."},
 {69,"Venno","Riveter","I took a man's mail apart to mend it. Three rings had grown right through his ribs.","Don't tell me he was still in it."},
 {44,"Rhela","Dyer","The river runs red at the turn of the wheel. I get a fine scarlet. My hands won't come clean.","I liked that colour. Now I'll see your hands every time."},
 {72,"Tarin","Night porter","You went upstairs with a candle. Then the door swung wide and there you stood again. I could see the first flame through the boards over my head.","I bolted the door. In the morning the wet prints were on my side of it."},
 {62,"Ilar","Quartermaster","The armour comes back empty. Every buckle still fastened. I put my son's away before they could sell it again.","Show me the mark. I'll look for it on the road."},
 {36,"Ravan","Bone setter","I put a shoulder back in for a man from the hill. His arm reached across the table and tried to choke him.","He was holding it down when I saw him. I thought he was cold."},
 {61,"Keld","Ore buyer","A tooth with a gold filling turned up in the ore. We used to play dice with the man it came out of.","Edric? Gods, I was hoping he'd run."},
 {43,"Irna","Spinner","I found a strip of gut in the wool. Tied with the knot we use to lead a blind calf.","Cut it loose. Please. I can hear it pulling."},
 {67,"Vara","Guest at the Mare","I paid for a bed to myself. The other pillow is wet and there's a hollow where a head should be.","Take my chair by the fire. I'll sit up with you."},
 {64,"Korael","Hill watch","I'm having a bolt made for the village side of the well. I heard my own voice telling the children to climb down.","Make it two. I'll pay for the second when I get back."}
};
_Static_assert(countof(ward)==countof(rounds),"Every resident needs a route");
static struct Walker {float leg,x,y;int cell;} townsfolk[countof(ward)];
static int visitor,answering;
static void walkWard(float elapsed){
 each(i,rounds){
  Walk a=rounds[i];if(a.z!=g.zone)continue;
  struct Walker *w=townsfolk+i;
  float len=a.dx+a.dy,rest=34+(i*13)%49,half=len+rest;
  if(!w->x)w->leg=rng(170+i)*2*half;
  float t=fmodf(w->leg+elapsed*(18+i*7%19),2*half);
  int back=t>=half;
  float step=lo(len,t-back*half),u=back?1-step/len:step/len;
  float x=a.x+u*a.dx,y=a.y+u*a.dy;
  if(dist(x,y,g.x,g.y)<36){
   if(!w->x){w->x=x;w->y=y;}
   w->cell=direction(g.x-w->x,g.y-w->y);continue;
  }
  w->x=x;w->y=y;w->leg=t;
  w->cell=step<len?4+(!back)*8+((int)(step/6)%8):a.dx?(back?1:3):(back?0:2);
 }
}
static int nearWard(int other){
 if(duel||won||g.guard==1||other)return -1;
 float best=54;
 int id=-1;
 each(i,rounds)if(rounds[i].z==g.zone){
  struct Walker w=townsfolk[i];float d=dist(w.x,w.y,g.x,g.y);
  if(d>=best)continue;
  int free=1;
  for(int k=1;k<5;k++)if(solid(g.x+(w.x-g.x)*k/5,g.y+(w.y-g.y)*k/5))free=0;
  if(free){id=i;best=d;}
 }
 return id;
}
static void greetWard(int i){
 visitor=i;answering=0;talk(WARD_TALK);
 struct Walker *w=townsfolk+i;
 g.face=direction(w->x-g.x,w->y-g.y);
 w->cell=direction(g.x-w->x,g.y-w->y);
}
static void wardSpeech(){
 const Neighbour *a=&ward[visitor];
 if(visitor==35&&!answering){
  twoJunes(0,0);testimony("Tarin    /    Night porter",a->line,"E    Continue");return;
 }
 conversation(a->face,answering?"June":a->name,answering?a->answer:a->line,NULL,0,a->trade);
}
