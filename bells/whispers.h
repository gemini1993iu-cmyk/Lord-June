// The first 24 keepsakes are hidden in the old world. The next 24 are
// arranged by room. Each fourth inner station is an active trial.
typedef struct {int z,x,y; const char *title,*hint,*story;} Trace;
static const Trace thresholds[]={
 {6,545,162,"The Night Office","Archives  /  East shelves",""},
 {9,516,296,"The First Furnace","Castle forge  /  Cold anvil",""},
 {10,1164,818,"The Drowned Sluice","Aster  /  South quay between silk and ale",""},
 {1,184,332,"The Hushwood","King's Way  /  South bank near the west gate",""},
 {27,490,349,"The House of Sleep","Bell Inn  /  Pilgrim's bookcase",""},
 {3,325,452,"The Hollow Choir","Lorkarada  /  West edge of the climb",""}
};
static const Trace traces[]={
 // The household
 {4,151,346,"The moth in the rug","Brass Hart attic  /  White fur","A green moth eats six neat holes in the hide. Beneath it, a child's drawing of a flower. I drew it to keep bad dreams out. Why has someone drawn a door inside it?"},
 {5,105,320,"An axe for a king","Gallery  /  West bench","Someone has cut a tiny axe under the seat. Below it, in a fine royal hand, 'Oren was here.' A smaller hand adds, 'Oren shall pay for the bench.'"},
 {12,711,301,"Honey on a hinge","Landing  /  East end of the runner","A pot of honey keeps the hinge quiet. A page has been slipping out at night. His wet prints go up to the archives. None come back."},
 {0,190,486,"The little king","Hall  /  West bench","A doll carved from a wine cork. It wears my father's face. Pull the thread and its mouth opens. 'June, let me in.' My father never called me June. To him I was always Pip."},
 // The smiths
 {8,145,348,"A cook's nail","Kitchen  /  Black pot","Bess has a nail for each hungry mouth. She hangs a bowl from it. Here is one marked for the man who stole her wages. 'Aye, he eats too.'"},
 {13,326,372,"The dog's key","Lower court  /  Last bale","A key hangs low enough for a dog to reach. A note says, 'If I come home and do not know the door, turn me round. The old hound will take me in.'"},
 {15,474,356,"An empty coat","Royal Forge  /  Twin stones","A small coat of mail. No holes. No rust. The smith has taken every ring apart and put it back. Once a year she makes it a little bigger."},
 {18,128,306,"Handbook of war","West Armoury  /  Spear rack","The first nine pages show how to take a hill. The last page folds out to the length of my arm. It lists the names of the men it took."},
 // Aster
 {10,295,253,"The mint's mistake","Aster  /  North of the first stall","A copper stamp has the King's face on both ends. 'For the toss before a duel.' Now I know how Alden always got the sun behind him."},
 {16,505,331,"The wooden sword","Silk House  /  East dress stand","A sword for a child, wrapped in silk. The blade reads, 'For my brave lad.' The silk reads, 'Please be a baker.'"},
 {14,114,319,"The leaf that listens","Moon Apothecary  /  West planter","I tell the plant a lie. Nothing. I tell it I was afraid at the ford. Every leaf turns towards me. Behind the wall, someone takes a slow breath."},
 {25,534,302,"A stolen hour","Rose chamber  /  Little tree","A key in the soil. A thief has left a note. 'I took the hour you spent waiting for him. I gave it to a boy who had an hour left with his mother.'"},
 // Road
 {11,186,387,"The watchman's hammer","East gate  /  West barricade","A guard has worn three dents in the rail. A strip of cloth hangs below. 'Knock twice. Wait. Knock once. Your girl will open the door.'"},
 {1,1152,229,"The hollow oak","King's Way  /  North of the duel ground","A purse in a hollow tree. Each coin is wrapped in a name and a sum. One is my own. I lent a boy two copper pieces at the ford. He has paid me back in gold."},
 {1,691,363,"The green tooth","King's Way  /  South of the broken cart","A green tooth in the mud. It bites my glove. I put it down. A second bite takes the thread out of my cuff. A very small tailor lives here."},
 {10,1623,393,"The horse tax","Aster  /  East end of the south benches","One carrot. A city order on the back of a bill. 'Horses pay no toll.' A hoof print appears below. 'Nor shall we.'"},
 // Pilgrims
 {22,540,344,"A room for the sea","Bell Inn  /  Drum","A guest paid for a room with a song. On the last night he left a verse behind. Hold the paper to your ear. Waves break on a shore Melior lost in the war."},
 {26,152,316,"The bedpost","Loft  /  West desk","A blunt knife and six cuts, one for each night a little girl slept here. The seventh runs up the wall and down the other side of the locked door."},
 {23,461,289,"The left hand","Oak & Iron  /  Red shield","A left-handed shield with three leather loops. One for each finger Queen Yseld lost. The maker did not know her. She sent it back with a drawing of her hand and a kind note."},
 {21,415,350,"The soft crown","Wool & Linen  /  Spinning wheel","A crown of wool, just right for a calf. The label says, 'Her Grace Clover, First of Her Name, Bane of Cabbages.' Someone has ordered a larger one for next spring."},
 // The hill
 {7,131,348,"The little shield","Chapel  /  West pews","A shield small enough to cover a mouse. The mice have built a chapel under the pew. Their little goddess holds a crust of bread in each hand."},
 {19,475,337,"A spoon of summer","Hedge Remedies  /  East pot","A spoon of honey. The jar is dated the day before the sky went black. For one breath I smell cut hay and hear a whole town at supper."},
 {20,485,346,"The eighth oar","Village Forge  /  Great timber","An iron point for an oar. A smith scratched a name where the wood would hide it. IVEN. Even if every book burns, the river will know who rowed."},
 {2,1082,432,"A cold supper","Mondu  /  East fence below the shed","A plate of eggs, set for someone just outside the fence. The salt is on the wrong side. I turn the plate round. Now it is set for someone under the earth."},
 // Night Office
 {28,91,246,"The clerk's cup","West desk","'I took down the words of those who wished to help. Say what you say when the lost come home. We put each welcome in a bell. It led twelve boats through the fog.'"},
 {28,499,314,"A locked drawer","Brass chest","A letter from King Talven. 'My son is out there. You have asked every willing soul. Now take a word from every house. Bring my boy home.' The seal is still wet."},
 {28,546,232,"Pay for a voice","East desk","One gold for every voice taken. The clerk writes, 'The young prince came back. At his own door he bowed to his mother and asked if she had a room for the night.'"},
 {28,319,160,"The three clocks","Clerk's table","The clerk hid the first rule in the clocks. Only one clock bears no royal seal. Its hands point to the hour when the boats came in. Who gave the first words?"},
 // Furnace
 {29,183,217,"A pot of silent iron","Black pot","A mould bears a woman's thumbprint. 'I gave my voice for a night. I woke with my baby's name still on my lips. All was well until the King changed the rule.'"},
 {29,447,225,"The missing breath","Copper vessel","'Iron can hold a voice. It cannot know when to stop. Leave a breath between the last two blows. Give the speaker time to say enough.'"},
 {29,440,333,"Seven test bells","Blue ore","Three heavy blows split the first bell. Three light ones cracked the next five. On the seventh, the smith struck twice, waited, then struck once. The metal sang."},
 {29,320,145,"The smith's rest","Inscribed stone","The stone rings when I touch it. I have three blows to give. If I bring them down too fast, the bell will never let the speaker go."},
 // Water
 {30,135,310,"A boy in a bottle","Blue bottles","A boy in the glass calls for his mother. I turn the bottle over. Now a woman calls for her boy. I have heard them both before. Both voices are mine."},
 {30,520,309,"The miller's wife","Two urns","'He knew my face. He knew our street. He even knew how much we owed for flour. But he stood in the rain and asked if he might come in.'"},
 {30,454,342,"The way back","Jar by the steps","'With each stolen call we lose a little of home. I poured his words back where he first spoke them. He walked straight in and put his wet boots on my clean floor. I kissed him.'"},
 {30,320,117,"Turn the water","Under the arch","Water waits behind three gates. Each drop holds a word. Where did the miller's wife send the words that brought her husband home?"},
 // Wood
 {31,218,332,"A pot of milk","By the web","Milk for the creatures of the wood. A note in a child's hand. 'You can call a cat with a bell. You can only keep one with milk.'"},
 {31,489,165,"The bee keeper","Straw hive","'Last night I heard my wife singing at the tree. She was beside me, fast asleep. I took one step. Our old dog took my sleeve in his teeth.'"},
 {31,384,280,"A dog's lesson","Fallen log","'I called my dog. The tree called him too. He stood between us, nose up. Then I held out my hand. He knew the smell of the soap we make at home.'"},
 {31,320,178,"The call in the oak","Tree hollow","My voice comes out of the tree. A lost hound whines between us. If he goes into the hollow I shall never get him back. He watches my hands."},
 // Shelter
 {32,155,303,"A pilgrim's supper","Small table","'A woman took me in. I told her the bell had called me away from my bed. She said it was safe to sleep. She would sit at the door till the second watch.'"},
 {32,490,296,"The third watch","Sacks","'I woke to see her nodding. So I took her place. At dawn her son came to relieve me. He had been missing since the first toll. She slept through his return.'"},
 {32,106,164,"The four keys","Wooden beds","Four keys are cut into the bed. A child has written a counting song. 'One for the flame. Three for my name. Two at the door. Then one as before.'"},
 {32,320,143,"The waking song","Organ","One set of keys bears the numbers 1 to 4. The little song by the beds tells the next watcher when to rise. Play it here."},
 // Choir
 {33,143,168,"What we paid","West crystal","'The King kept the bell. No boat was lost that winter.' A list of houses follows. Against each, a question in a different hand. 'Is this where I live?'"},
 {33,509,169,"The empty road","East crystal","'I cut the rope one spring. My mother knew our door again. That night in the fog a boat ran on the rocks. We heard the men calling till dawn.'"},
 {33,455,345,"The white thread","Chest by the steps","Five short ropes lie in the chest. Each ends in a loop that slips off at a touch. Five people could take a watch in turn. Any one could let go."},
 {33,320,179,"The last call","Under the arch","The bell asks in my father's voice. 'Pip, may I come in?' It has learnt the name he gave me. Outside, fog covers the ford. There are boats on the water."}
};
