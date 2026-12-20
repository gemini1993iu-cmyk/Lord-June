case 90:S(16,"A barefoot herder came by night, Lord June. The King bids thee attend him.","Bid the King I come at once.","Is the herder hurt?");
case 91:S(16,"She wore through both shoes on the road. I lent her mine for the way home. My feet can wait.");
case 92:S(16,"Take the south stair down one floor. The King holds court through the west door.");
case 16:S(16,"My orders were to wake thee. If thou shouldst fall asleep again, I suppose I must start over.");
case 17:
 if(g.page==3)S(17,"Seven names on the charter of Mondu. A whole village born of one narrow bridge.");
 if(g.page==2)S(17,"Aye, that is the leaf! Look here. A cattle road ran under the village square. The entrance lay beneath a well.");
 if(g.page)S(17,"The loose leaf went out with a tray of pies. Seek it on the long tables in the kitchen.");
 S(17,"The charter of Mondu lacks its last leaf. Yesterday our cook fetched some parchment. I fear she meant to bake on it.","I shall search the kitchen.","Thy books are safe from me.");
case 18:
 if(g.song==2)S(18,"Hear it linger? They say that in Mondu even the stone remembers a tune.");
 S(18,g.song?"Try the four notes once more. Listen, then answer on thy ocarina.":"Hast thou an ear for music? Our oldest prayer has only four notes. Shall I teach thee?","Play the prayer for me.","Another time, Sister.");
case 818:S(18,"Listen to the four notes. When the last one fades, play them back.");
case 819:S(0,"Play the prayer");
case 820:S(18,"Aye! Even the high window sang with thee. Take this silver reed. A little music does the heart good.");
case 821:S(18,"The echo wandered. Our tune rises twice, then drops. Shall we try once more?","Let me hear it again.","I shall return.");
case 19:
 if(g.loaf==2)S(19,"They shared it? Wonders never cease. A warm crust for thee as well, lad.");
 if(g.loaf)S(19,"Give the loaf to Captain Brann at the east gate. If he tries to pay thee, pinch his ear.");
 S(19,"My two lads stand watch at the east gate. Neither will leave his post for breakfast. Wilt thou take them a loaf?","Wrap it well, good cook.","I have a summons to answer.");
case 20:
 if(g.pin==2)S(20,"A straight wheel and a true pin. That cart will outlive its owner.");
 if(g.pin==1)S(20,"The wheel pin goes to Edrin, near the last market stall. It will keep his cart on the road.");
 S(20,"Edrin's cart shed a wheel again. I have forged a new pin. Aye, that is the third this week.","I shall take it to him in the market.","What breaks so many pins?");
case 822:S(20,"He drives the old cattle road. There are holes in that road deep enough to drown a horse.");
case 21:
 if(g.pin==1)S(21,"A pin from the forge! Now I can leave before dark. Take my flask. And listen, my lord. The road rings hollow east of the spring.");
 if(g.pin)S(21,"Three wheels lost in a week. I shall take the high road from now on.");
 S(21,"Stuck here till the smith sends a wheel pin. Wouldst thou call in at the castle forge for me?");
case 22:
 if(g.loaf==1)S(22,"Mother's bread! Quick, tear it in two while my brother looks away. I owe thee a draught for this.");
 if(g.pass&1)S(22,(g.pass&2)?"The road lies open. Go east and keep to the path.":"Ask my brother for the road word. He stands farther east.");
 if(!g.mission)S(22,"No one leaves without a royal writ. The King holds court in the west hall on the middle floor.");
 if(g.guard!=2)S(22,"Sir Alden must see thee in the King's Hall. He trains every rider before they cross the wood.");
 S(22,"Thy writ, my lord. A man in a red hood passed here at dawn with an empty cart. Writ or no, I should have stopped him.","Show the King's seal.","What made thee doubt him?");
case 823:S(22,"He sang a woman's song. After he passed, I heard the very same song beneath my feet.");
case 824:S(22,"The seal is good. Ask my brother Hugh by the last pillar for the road word.");
case 23:
 if(!(g.pass&1))S(23,"Captain Brann must see thy writ first. He stands west of me.");
 if(g.pass&2)S(23,g.word==1?"The bell. Good. I knew thee by thy voice, but I gave my word to ask.":"The ferryman. Well remembered, my lord. I have kept thy word safe.");
 S(23,"A beast at the gate once spoke with my own voice. Since then each traveller chooses a word for his return. What shall thine be?","The bell.","The ferryman.");
case 825:S(23,g.word==1?"The bell, then. Should a second June come calling, I shall ask him what rings at dusk.":"The ferryman. My mother sang of him. I shall remember. The gate is open.");
case 24:
 if(g.ballad)S(24,"My mother taught me the last verse in Mondu. The children there still sing it at the well.");
 S(24,"A verse for thy journey, my lord? I know a merry one, and a true one.","The merry one.","Sing me the truth.");
case 826:S(24,"The King did lose his golden shoe, the cook did bake it in a stew. I dare not sing the rest this close to court.");
case 827:S(24,"The eighth man could have crossed the ford. He chose to hold the line. The seven lived to tell his tale. No stone shall bear his name.");
case 25:S(25,"The archives lie east of thy chambers. One floor down, the King's Hall faces the chapel. The smith and the cook share the lower court.","And the capital?","My thanks.");
case 828:S(25,"Take both flights down, my lord. South of the lower court, the steps open onto Aster market.");
case 26:S(26,"One of my messengers returned from Mondu without his horse. The poor beast would go no farther than the wood.");
case 27:S(0,g.secret&1?"The note reads, \"A knight may sleep at noon if he calls it a vigil.\"":"An old note, in my own hand. \"A knight may sleep at noon if he calls it a vigil.\" A sound rule.");
case 28:S(0,g.page==3?"Butter and crumbs. No more state papers.":"A pie cools on a scrap of vellum. Beneath a greasy thumbprint I can make out the seal of Mondu.");
case 29:S(0,"A little brass plate. \"To the man who held the ford.\" Someone has tucked a silver coin behind it.","Leave it for the ferryman.","Turn the coin over.");
case 829:S(0,"On the back, a tiny engraving. Eight folk stand upon the bridge. Someone gave him a kinder ending.");
case 30:S(0,"A sheet of music lies open. D, F sharp, A, E. The last note is smudged where many fingers have traced it.");
case 31:S(0,"An abandoned ledger. Every eighth loaf is marked for a nameless traveller. The custom is older than the castle.");
case 32:S(0,"A tiny iron sword. The smith has engraved it with the words, \"For slaying very small dragons.\"");
case 33:S(0,"The King's first decree, in a child's hand. \"No one shall put turnips in a pie.\"");

case 34:
 if(g.vigil)S(0,"The eighth place on the board lies empty. Tomorrow the baker will fill it again.");
 if(!(g.secret&16)&&g.ballad!=2)S(0,"Seven loaves for sale. One set apart, with an oar pressed into the crust. Perhaps the cook's ledger tells why.");
 S(0,"The eighth loaf. A label reads, \"For the keeper of the ford. Lower at dusk into the well of Mondu.\"","Carry it to the well.","Leave it here.");
case 35:S(0,"The dealer weighs old iron. In the pan lies half a clapper. The smith's stamp reads, \"Bell of Mondu. Recast twice.\"");
case 36:S(0,"Seven strokes cut deep in the wood. An eighth is barely visible. Someone still comes here to trace it.");
