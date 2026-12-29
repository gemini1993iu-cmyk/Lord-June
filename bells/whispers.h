// The first 24 keepsakes are hidden in the old world. The next 24 are
// arranged by room. Each fourth inner station is an active trial.
typedef struct {int z,x,y; const char *title,*hint,*story;} Trace;
static const Trace thresholds[]={
 {6,545,162,"The Night Office","Archives  /  East shelves",""},
 {9,516,296,"The First Furnace","Castle forge  /  Cold anvil",""},
 {10,1164,818,"The Drowned Sluice","Aster  /  South quay between silk and ale",""},
 {1,184,332,"The Hushwood","King's Way  /  South bank near the west gate",""},
 {27,490,349,"The House of Sleep","Grey Mare  /  Pilgrim's bookcase",""},
 {3,325,452,"The Hollow Choir","Lorkarada  /  West edge of the climb",""}
};
static const Trace traces[]={
 // The household
 {4,151,346,"A moth in the hide","Brass Hart attic  /  White fur","A green moth is sewn into the skin. The stitches spell Pip. My father called me that the night he pulled me out. I have never told the innkeeper."},
 {5,105,320,"The headsman's wage","Gallery  /  West bench","An axe lies under the bench. The blade is clean. The block is soaked through. His note says the man lies buried on the hill. The shadow is still here. It reaches for the handle."},
 {12,711,301,"The amber vial","Landing  /  East end of the runner","Amber runs up the glass towards the stair. In it a tiny man pounds against the stopper. His livery belongs to the night watch."},
 {0,190,486,"Talven's heir","Hall  /  West bench","Under the doll's head, a scroll sealed by Talven. 'Omnia, give my son another morning. Take a soul from each house. Start with mine.'"},
 // The smiths
 {8,145,348,"The bone handle","Kitchen  /  Black pot","Bess keeps a file beside the pot. Every morning a name grows out of the bone handle. She files it flat before the men come in to eat."},
 {13,326,372,"A key for the dead","Lower court  /  Last bale","Folded in a burial cloth is a brass key. 'For the byre at Mondu.' It turns in a lock I cannot see. Something large shifts in the straw."},
 {15,474,356,"The empty coat","Royal Forge  /  Twin stones","The mail stirs as I pass. A voice begs me to fetch the man who wore it. He was buried at dawn with his hands chained to his sides."},
 {18,128,306,"A binding in skin","West Armoury  /  Spear rack","A manual on catching spirits. The leather cover prickles under my thumb. The last page is a receipt for a consignment of live cattle."},
 // Aster
 {10,295,253,"The ferryman's face","Aster  /  North of the first stall","Iven's face was hammered into the coin before his body was cold. Hold it edgeways and you can see him struggling to breathe."},
 {16,505,331,"A needle for two","Silk House  /  East dress stand","One point for the living, one for the dead. The seamstress blistered her fingers sewing a second shadow to a watchman's coat."},
 {14,114,319,"The listening plant","Moon Apothecary  /  West planter","A leaf folds round my finger. Through the roots I hear a woman naming the men who cut her throat. She starts with a name I know. Loran."},
 {25,534,302,"A key in the soil","Rose chamber  /  Little tree","Under the roots lies a key wrapped in a rent slip. The burial roll says Loran died on Tuesday. He paid for this bed on Friday. The ink is still damp."},
 // Road
 {11,186,387,"A private signal","East gate  /  West barricade","A hammer under the rail. A warning scratched into the wood. 'Two knocks, wait, then one. A spirit can mimic your face. It cannot bear the wait.'"},
 {1,1152,229,"The listening oak","King's Way  /  North of the duel ground","A wet parcel is nailed inside the trunk. It contains a dog's collar and a lock of my hair. The tree asks why I left it alone in the river."},
 {1,691,363,"The green tooth","King's Way  /  South of the broken cart","The cart split a root. In the wound lies a green charm on a leather cord. As I reach for it a voice at my shoulder whispers, 'Pip.'"},
 {10,1623,393,"The price of passage","Aster  /  East end of the south benches","A tally charges each carter for the living souls in his cart. The road out is free. At the foot of the page the clerk has written my name twice."},
 // Pilgrims
 {22,540,344,"A second guest","Grey Mare  /  Drum","The skin of the drum is warm. Ansel's account of the rescue is tucked under its cord. 'The boy coughed up mud. The father was still on the bank. Something in the water had his face.'"},
 {26,152,316,"The notch in the post","Loft  /  West desk","Someone has carved the outline of a wrist into the bedpost. From the scratches, the iron went on whilst its owner was still asleep."},
 {23,461,289,"A left hand","Oak & Iron  /  Red shield","The grip is worn to the grain. My fingers fit it perfectly. A soldier's spirit trapped under the boss tells me I used to fight left-handed."},
 {21,415,350,"A shroud unpicked","Wool & Linen  /  Spinning wheel","Grey wool comes off the spindle as black hair. It smells of the river. A label says the cloth came from a boy who would not stay dead."},
 // The hill
 {7,131,348,"A shield for Iven","Chapel  /  West pews","The prayer on the shield is written backwards. I hold it to a candle. 'Iven, if you can hear me, I am still on the bank.' His mother's hand."},
 {19,475,337,"A cold blade","Hedge Remedies  /  East pot","A blade buried in the pot bears a dried crust of salt. A note says to use it only on the thread between a soul and its keeper."},
 {20,485,346,"The hollow ring","Village Forge  /  Great timber","A ring found in the ashes bears Talven's seal. Inside, a seam fine as a hair. A wisp of blue escapes and claws its way into the timber."},
 {2,1082,432,"Supper for the herd","Mondu  /  East fence below the shed","Warm mash sits untouched. With each breath I take, the steam gathers into a row of human faces. All of them look towards Lorkarada."},
 // Night Office
 {28,91,246,"Anwen's deposition","West desk","The first wardens offered their own spirits for a night at the ford. Each gave consent before a witness. At dawn they were free to go."},
 {28,499,314,"A royal amendment","Brass chest","Talven has struck out the words 'of my own will'. The new law gives the Crown a share of every soul born on either bank. He calls it the tithe."},
 {28,546,232,"The copied names","East desk","A payment to the undertaker for a list of names. A second payment to put those names on the muster roll. Loran is still drawing his wage."},
 {28,319,160,"The clerk's oath","Clerk's table","A shadow leaves the clock and leans across the desk. 'Before Talven changed the law, whose souls could we take?'"},
 // Furnace
 {29,183,217,"A pot of black iron","Black pot","Each link in the chain carries a name. When the metal cools the man it belongs to forgets a face. My father forgot mine first."},
 {29,447,225,"The smith's confession","Copper vessel","A spirit will slip between blows if the smith leaves room for a breath. Talven had the smith blinded. His hands still knew the way."},
 {29,440,333,"A seam in the ore","Blue ore","The smith scratched his method in the blue crust. 'Two blows. Let the soul draw breath. A final blow to break the link.'"},
 {29,320,145,"The broken shackle","Inscribed stone","The anvil is warm. A face takes shape in the iron. 'Strike as the blind smith taught you. Hurry. I have forgotten my daughter's eyes.'"},
 // Water
 {30,135,310,"The boy in the jar","Blue bottles","The date on the jar is the day they pulled me out. A boy puts his face to the glass. As I watch, he grows up. The nick on his lip is still bleeding."},
 {30,520,309,"The miller's widow","Two urns","She buried him above the mill. Every night the wheel called her down to the water in his voice. She burned it. Look at the ash in these jars."},
 {30,454,342,"A return address","Jar by the steps","The glaze bears a warning. 'At the last lamp the living turn back. Raise the sluice. Let the dead cross alone. Never open the channel to the houses.'"},
 {30,320,117,"The sluice keeper","Under the arch","Pale shapes knock against the bars. The keeper offers me his lever. 'Which way do I turn the water when the last lamp is lit?'"},
 // Wood
 {31,218,332,"Milk for a spirit","By the web","The milk trembles. Tiny wet paws cross the dust towards the web and vanish. Something purrs in the empty space beside my ear."},
 {31,489,165,"The hive of mouths","Straw hive","Every bee in the hive speaks in my mother's voice. I ask what name she gave me. The whole wood goes quiet. Then the trees start guessing."},
 {31,384,280,"A blind hound","Fallen log","A huntsman cut this into the log. 'The dead can steal a voice. They cannot steal a scent. I held my hand out and the old hound knew me.'"},
 {31,320,178,"The thing in the oak","Tree hollow","My voice pours out of the hollow. A hound bares his teeth, uncertain which of us to tear apart. How do I make him know me?"},
 // Shelter
 {32,155,303,"A pilgrim's portion","Small table","A meal for the watcher, untouched. The ward took her spirit into the river. Her body stayed behind, chewing long after the plate was empty."},
 {32,490,296,"The last watch","Sacks","A pilgrim has tied the sacks into a bed. 'Wake the watchers before dawn or their souls will take root in the stones.'"},
 {32,106,164,"The waking prayer","Wooden beds","A sequence cut into the bed frame. 'Second breath, fourth breath, first breath, third.' The same numbers are worn into the organ keys."},
 {32,320,143,"A breath on the keys","Organ","A woman lies rigid behind the pipes. Her lips move without sound. Play the waking prayer before her spirit forgets the way back."},
 // Choir
 {33,143,168,"The cost of safety","West crystal","The crystal shows the ford. Every boat comes home. A girl takes her father's hand and asks the stranger to help her find her father."},
 {33,509,169,"The cost of mercy","East crystal","A woman slashes the threads. The dead cross alone. Fog closes over the river. By morning the banks are strewn with broken oars."},
 {33,455,345,"The white thread","Chest by the steps","My father's thread is still white. He gave his last years for my first breath. There is another way. The living can take turns at the ford."},
 {33,320,179,"A soul for the ford","Under the arch","My father's face forms in the stone. 'I promised them one night, Pip. I've forgotten how many mornings I've seen. Will you take the lamp?'"}
};
