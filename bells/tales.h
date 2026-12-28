case 90:S(16,"June, there's work at the keep. The King's chamberlain wants a tracker who can keep his mouth shut. I told him you charge extra for that.","What sort of work?","Does he pay on time?");
case 91:S(16,"At the end of every job. Fifteen seals in his book will earn you an audience with the King. I'd settle for a hot pie.");
case 92:S(16,"Something odd about the night watch. Go down through the taproom and head north. Follow the road west to the lower court. Ask for Veyran.");
case 16:S(16,"Veyran wears the blue coat. Look to the left of the broad stair in the lower court.");
case 17:
 if(g.page==2)S(17,"Aye, that is the leaf! Look here. A cattle road ran under the village square. The entrance lay beneath a well.");
 if(g.page)S(17,"Search the long table in the kitchen. Look for the seal of Mondu among the orders for the fire.");
 S(17,"Someone cut the last leaf from the charter of Mondu. Bess found a bundle of old deeds set aside for the kitchen fire.","I shall search the kitchen.","I have business elsewhere.");
case 18:
 S(18,g.song?"Try the four notes once more. Listen, then answer on your ocarina.":"Do you have an ear for music? Our oldest prayer has only four notes. Shall I teach you?","Play the prayer for me.","Another time, Sister.");
case 818:S(18,"Listen to the four notes. When the last one fades, play them back.");
case 819:S(0,"Play the prayer");
case 820:S(18,"Aye! Even the high window sang with you. Take this silver reed. A little music does the heart good.");
case 821:S(18,"The echo wandered. Our tune rises twice, then drops. Shall we try once more?","Let me hear it again.","I shall return.");
case 19:
 if(g.warningSent)S(19,"Give my son Brann the warning at the east gate. Let no one else read it.");
 S(19,"I found my sons on the roll of the dead. Brann and Hugh are both on watch tonight. Take this warning to Brann, I beg you.","Seal it. I shall go myself.","Give me a little time.");
case 20:
 if(g.pin==1)S(20,"The wheel pin goes to Edrin, near the last market stall. It will keep his cart on the road.");
 S(20,"Edrin's cart shed a wheel again. I have forged a new pin. Aye, that is the third this week.","I shall take it to him in the market.","What breaks so many pins?");
case 822:S(20,"He drives the old cattle road. There are holes in that road deep enough to drown a horse.");
case 21:
 if(g.pin==1)S(21,"A pin from the forge! Now I can leave before dark. Take my flask. And listen, June. The road rings hollow east of the spring.");
 if(g.pin)S(21,"Three wheels lost in a week. I shall take the high road from now on.");
 S(21,"Stuck here until the smith sends a wheel pin. Would you call in at the castle forge for me?");
case 22:
 if(g.warningSent==1)S(22,"Dead since Tuesday? Hugh and I stood at the burial pit that day. There were two shrouds too many. Here, take my last cordial.");
 if(g.pass&1)S(22,(g.pass&2)?"The road lies open. Go east and keep to the path.":"Ask my brother for the road word. He stands farther east.");
 if(!g.mission)S(22,"No one leaves without a royal writ. Earn fifteen seals from Veyran in the lower court before you seek the King.");
 if(g.guard!=2)S(22,"Sir Alden must see you in the King's Hall. He trains every rider before they cross the wood.");
 S(22,"Your writ, June. A man in a red hood passed here at dawn with an empty cart. Writ or no, I should have stopped him.","Show the King's seal.","What made you doubt him?");
case 823:S(22,"He sang a woman's song. After he passed, I heard the very same song beneath my feet.");
case 824:S(22,"The seal is good. Ask my brother Hugh by the last pillar for the road word.");
case 23:
 if(!(g.pass&1))S(23,"Captain Brann must see your writ first. He stands west of me.");
 if(g.pass&2)S(23,g.word==1?"The bell. Good. I knew you by your voice, but I gave my word to ask.":"The ferryman. Well remembered, June. I have kept your word safe.");
 S(23,"A beast at the gate once spoke with my own voice. Since then each traveller chooses a word for his return. What will yours be?","The bell.","The ferryman.");
case 825:S(23,g.word==1?"The bell, then. Should a second June come calling, I shall ask him what rings at dusk.":"The ferryman. My mother sang of him. I shall remember. The gate is open.");
case 24:
 if(g.ballad)S(24,"My mother taught me the last verse in Mondu. The children there still sing it at the well.");
 S(24,"Two songs survived the siege, June. One was banned by the Crown. The other is sung at the well.","Sing the forbidden verse.","Sing me the truth.");
case 826:S(24,"When the tide ran black, the prince came back. He tapped on the lid of a sailor's chest. His mother knew him by his ring.");
case 827:S(24,"The eighth man could have crossed the ford. He chose to hold the line. The seven lived to tell his tale. No stone shall bear his name.");
case 25:S(25,"The archives lie east of the infirmary. One floor down, the King's Hall faces the chapel. The smith and the cook share the lower court.","And the capital?","My thanks.");
case 828:S(25,"Take both flights down, June. South of the lower court, the steps open onto Aster market.");
case 26:S(26,"One of my messengers returned from Mondu without his horse. The poor beast would go no farther than the wood.");
case 27:S(0,"A note in my own hand. The ink is barely dry. I have no memory of writing it.");
case 28:S(0,g.page>=2?"A cut binding thread. The seal is safely in my keeping.":"The missing leaf. Someone marked the wells of Mondu in red ink, then struck a line through every house above them.");
case 29:S(0,"A little brass plate. \"To the man who held the ford.\" Someone has tucked a silver coin behind it.","Leave it for the ferryman.","Turn the coin over.");
case 829:S(0,"On the back, a tiny engraving. Eight folk stand upon the bridge. Someone gave him a kinder ending.");
case 30:S(0,"A sheet of music lies open. D, F sharp, A, E. The last note is smudged where many fingers have traced it.");
case 31:S(0,"Seven survivors. An eighth name scraped away. The last line records a silver token left in Aster.");
case 32:S(0,"A broken blade, worn smooth at the hilt. The smith has stamped a burial number where the owner's name should be.");
case 33:S(0,"Seal the ford at dusk. Keep a record of the missing. No body shall be buried unnamed.");

case 34:
 if(g.vigil)S(0,"A pale ring marks the place where the token lay.");
 if(!(g.secret&16)&&g.ballad!=2)S(0,"A silver token bearing a broken oar. The records in the castle kitchen may explain why it lies here.");
 S(0,"The silver token. A label reads, \"For the keeper of the ford. Lower at dusk into the well of Mondu.\"","Carry it to the well.","Leave it here.");
case 35:S(0,"The dealer weighs old iron. In the pan lies half a clapper. The smith's stamp reads, \"Bell of Mondu. Recast twice.\"");
case 36:S(0,"Seven strokes cut deep in the wood. An eighth is barely visible. Someone still comes here to trace it.");
