// A reaction is a separate shot. There is no second call to the reward
// or quest code, even when the player returns via the journal.
enum {REFLECT=14};
static const char *thought;
static int afterThought,recall=-1,personalCue=-1;
static double thoughtStart;
static void reflect(const char *s,int back){
 personalCue=recall=-1;thoughtStart=now;thought=s;afterThought=back;menu=REFLECT;walking=choice=0;
}
static void finishThought(){
 if(key[ACT]||key[ESC]||key[JOURNAL])menu=key[JOURNAL]?0:afterThought;
}
static const char *answerTrace(int i){
 static const char *lines[]={
  "I bent that wing. The lid caught it when they shut the coffin. I tried to tell Mum.",
  "Look at the fingers. It's trying to put the axe back under the bench.",
  "Hold still, lad. I'm trying to get the cork out. Damn these hands.",
  "He wrote 'start with mine' so hard the nib went through. It's the only line they crossed out.",
  "I ate here yesterday. Bess, what do you do with the filings?",
  "That's the sound a cow makes when she can't get up. I can't even see the poor thing.",
  "I was at that burial. They told us the chains were an honour.",
  "This binding has a little scar where my thumb rests. I'm going to be sick.",
  "There's a purse full of these in the ferry house. All that time I thought I heard the water.",
  "Gods, I can see the second one pulling against the stitches. It wants out.",
  "Loran helped me up the bank. I remember his hands. I wish I didn't.",
  "Somebody's collecting his death money while he pays for a bed.",
  "Two up high... Go on. Do the low one. I'm here.",
  "I couldn't hold the collar and his hand. I was six. I was only six.",
  "Don't turn round. Let it say it again. Just once, I want it to be him.",
  "That's our landing. I'd know that broken step anywhere.",
  "Ansel drew this. He's been pouring my ale for years and he never said a word.",
  "I'm taking the chair tonight. With my back to the wall.",
  "My left hand. Mother used to tie it to my belt. She said I'd thank her one day.",
  "That smell won't come off my hands. I know it. It's in my pillow too.",
  "Someone ought to sit with her. All these years I've been walking past her on my way to work.",
  "I could free a man with that. Or cut the last thing holding him here. How would I know?",
  "There's a little blue light in the King's ring. I've kissed that hand.",
  "One of them's mouthing a word. I know. I'm going up there. Just let me catch my breath.",
  "They went of their own will. And somebody cared enough to write that down.",
  "I can still see the words under the ink. A king can steal a whole life with one stroke.",
  "He draws more in death than I earn on my feet. His wife begs outside the bakehouse.",
  "A bill for keeping a boy alive. I wonder who settled mine.",
  "He knew the price of oats and the way to the mill. He looked at me and asked whose lad I was.",
  "His hands remembered. I'm going to have to use mine. I can't get them to stop shaking.",
  "Two blows and a breath. I can do that. Wait. Let me breathe too.",
  "What colour were her eyes? Tell me. If it happens again I'll remember for you.",
  "That's my face against the glass. If I break this thing, which side will I be on?",
  "She burnt the only thing that earned her bread so she could sleep.",
  "Mother made me carry the lamp home. She knew if I had both hands full I couldn't reach for him.",
  "There's a little patch of glass where his fingers were. It's still warm.",
  "Warm little paws. I didn't know how badly I wanted something alive beside me.",
  "She used to call me in for supper. For a heartbeat I could smell the onions frying.",
  "I used to curse that dog for nosing my pockets. Tonight I'd give him everything in them.",
  "Good lad. Come here. I know what you heard in there. I heard it too.",
  "If I take the spoon away, will she stop? No. Oh, mercy.",
  "I told the last watchman to get some rest. How long has he been sitting there?",
  "Two fingers on my chest, keeping time. I used to lie very still to make him start again.",
  "Easy, love. Spit it out. You're here. Take my hand if you need to.",
  "'Tell your mum I'm home, lad.' He said it straight to me. Then he asked me where his boy was.",
  "How do I tell a widow I knew the boat would go down before I cut the thread?",
  "Mum used to mend that cord with her teeth. There's still a bit of her blue thread in the knot.",
  "Look, Da. All the way over the knuckle. You said it would fit one day."
 };
 _Static_assert(countof(lines)==countof(traces),"One voice per trace");
 if(!i&&g.moth)return "I wrote that T for you, Da. You had your hand over mine. Why's it on this page?";
 if(i==36&&g.meals[5])return "You daft little fool. You came all this way looking for me. Come here, then. We go back together.";
 if(i==47&&g.soulLaw==2)return "Again, Mara. Throw it again. I saw a hand by the rocks.";
 if(i==47&&g.soulLaw==3)return "Mara put honey in mine. That's how he took it.";
 return lines[i];
}
static const char *stoneThought[]={
 "Seven of us owe him our lives. I didn't even know his name.",
 "She paid them herself? My wages are three weeks late. I know which of them I'd follow.",
 "I'd have torn the pipes out with my hands.",
 "He remembered the knots. A bowline, one handed. Then he'd turn to me and ask whose rope it was.",
 "Those dents are on the inside. I've been looking at the wrong side of the chain.",
 "She saved their names. I'll speak as many as I can before I go.",
 "I would have cut it too. God forgive me, I know I would.",
 "A fresh arm every watch. We could still do that. I'd take the first.",
 "I know that smile. I've stood in line for my wages in front of it."
};
static void reflectRelic(int k){
 static const char *lines[]={
  "Where's Torven? He stood in that same bloody water. Where's his frame?",
  "Three fingers. And the clerk still made her sign the order.",
  "The hands that dug that ditch must be dust. I drank from it this morning.",
  "A hundred years in a six-year-old body. Has anybody asked the boy if he wants another day?",
  "Orin ought to see this before the salt eats the rest.",
  "I can feel the deck shift under me. I swore I'd never get in that boat again.",
  "I saw this crack in the wax on a sack of flour. Why send a death roll to the kitchen?",
  "They drew his pay before the dirt was on him.",
  "Someone went to a lot of trouble to make this look like an accident.",
  "A round axle. I nearly let them hang a man for a pin that couldn't possibly fit.",
  "I almost took the coin. I don't much like what that says about me.",
  "It's still warm. It fits my little finger.",
  "Iven. There you are. They painted you out and kept the boat."
 };
 if(known(k)){reflect(lines[k],0);personalCue=k;}
}
static const char *deepThought[6][3]={
 {"I can hear my own breath coming back a little early.","She'd have walked straight up to Mara. I hope it was quick, old girl.","Twelve. Someone took the trouble to count them before a single stall was opened."},
 {"That loop's tight enough to cut to the bone.","A spider didn't burn the ends. A man knelt beside him and did this.","One set coming back. I'll be listening for that limp."},
 {"I can feel it beating through the stone. Slower than my heart.","It's still wet. There has to be something bleeding down here right now.","Paid by the pint. I know three men in Aster who'd sell their own blood for less."},
 {"That root moved when I touched the wall.","Get off my glove. Get the hell off me.","I saw Edric smile once. That tooth caught the sun."},
 {"I'd have to put my whole hand in there. No. I'll copy it from here.","I thought I was letting him out. What have I done?","That second voice is still talking when I take the stone away."},
 {"I kept looking for a way in. He's got his whole weight against it.","I can hear a baby at the well. They can hear me too, can't they?","I could keep quiet if it begged. If it called me Pip, I don't know."}
};
static const char *scrapThought[]={
 "I should have asked who else had a key.","I used to draw people like that. Before the river.",
 "Where's the end of that thread now?","There's still a nail on it. I thought it was a toggle.",
 "I used to swim under that wheel.","Some poor bastard worked his last day for nothing.",
 "She came here to tend his grave. Who taught her what to feed it?","She must have heard him. Why didn't she stop?",
 "I can feel the pick in my hands. I haven't slept since the gate.","Six lamps. I'm not going to count the shadows.",
 "Pip. I used to hate it. Just once more, I'd like to hear him say it.","If he knocks down low... will I draw the bolt?"
};
// Earlier finds have their own flags, outside the Book of Souls.
static void reflectField(int n){
 const char *line=NULL;
 switch(n){
 case 27:line="That's my hand. I always spoil the tail on the J. I don't remember writing a word of it.";break;
 case 28:line="I know two families on that hill. I ought to warn them before I hand this over.";break;
 case 829:line="Whoever cut that last little face into the coin wanted him to get home too.";break;
 case 30:line="A finger to the gap in his teeth, and out came that note. All I get is spit.";break;
 case 31:line="They made room in the book for a piece of silver. They could have left the man his name.";break;
 case 32:line="I've seen those numbers on the shrouds. They knew who was going to die before they made his sword.";break;
 case 33:line="No body without a name. What do they do when two of us turn up with the same one?";break;
 case 35:line="I felt the water in my nose. I could hear the man trying to breathe.";break;
 case 36:line="It fits my finger. Once round the bend, then straight down. How many times have I done this?";break;
 case 48:line="Locked from inside. Someone stayed in there with the herd.";break;
 case 49:line="Red clay. I'd better clean my boots before somebody comes asking about mine.";break;
 }
 if(line)reflect(line,0);
}

static void recallTrace(int i,int back){
 reflect(answerTrace(i),back);
 recall=i;
}
