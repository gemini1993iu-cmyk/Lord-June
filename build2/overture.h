typedef struct {int id;float t,x,y,span,dx,dy,zoom;int music,fx;char*top,*bottom;} Cut;
static Cut cuts[]={
{150,10,.5,.47,.99,-.03,0,.12,0,0,"",""},
{150,3.85,.54,.43,.89,-.13,.04,.19,0,5,"In old Melior, each village kept a bell.","At dusk it called the cattle home."},
{212,3.95,.81,.61,.38,-.32,-.06,-.24,0,8,"A herder knew the sound of her own bell,","even in the thickest mist."},
{12,2.65,.48,.55,.95,.09,.02,.25,38,54,"One eve, a second bell tolled beneath the hill.",""},
{12,3.45,.55,.61,.83,-.18,-.11,.11,38,62,"The gates of Hell swung wide.","Hagaraga, lord of demons, came forth."},
{12,4.05,.55,.61,.91,.04,-.12,.26,38,53,"\"All that breathes in Melior shall be mine.","Let the bells call them to me.\""},
{145,4,.35,.53,.59,.24,-.05,-.17,36,48,"His host swept down upon the grazing fields.","By dawn they had reached the walls."},
{179,3.68,.49,.54,.75,-.18,.01,.19,36,49,"The King sent his watch to the ford.","The millers stood beside them."},
{263,2.34,.44,.39,.86,.21,.095,.24,36,11,"At the ford they held till noon.",""},
{184,3.15,.56,.16,.91,-.13,.65,.18,36,60,"Then the line broke.","Blood ran through the mill race."},
{161,4.5,.57,.59,.84,-.16,.03,.2,36,50,"A ferryman led seven folk across the bridge.","He turned back alone to hold the ford."},
{274,4.54,.52,.39,.92,.14,.06,.16,37,61,"On the far bank, a mother lifted her voice.","\"Omnia, good Goddess, bless us. Keep us safe.\""},
{172,3.12,.48,.425,.66,.09,.025,.17,37,8,"One by one, the folk of Melior","took up her prayer."},
{268,2.87,.51,.26,.65,-.05,-.035,.23,37,47,"The thunder ceased. A woman stood in the ford.",""},
{269,4.58,.54,.5,.95,.07,.15,.18,36,48,"Omnia stepped between the host and the river.","\"These folk are free, and free they shall remain.\""},
{179,2.72,.34,.56,.58,.31,-.06,-.16,36,59,"For nine long days she fought beside them.",""},
{104,3.39,.54,.49,.92,.08,.02,.23,36,54,"Each time her staff met Hagaraga's blade,","a mountain split."},
{152,3.52,.65,.51,.55,-.16,.03,-.42,36,62,"The sea rushed in through the wounds.","It swallowed cities whole."},
{55,3.9,.54,.56,.82,.02,.12,-.055,4,41,"On the tenth morning, two thirds of the world","lay in ruin."},
{268,4.23,.565,.265,.47,.035,.086,-.12,37,13,"Omnia stayed her hand.","Through the din she heard the mother still praying."},
{104,4.66,.51,.43,.84,-.07,.01,.12,37,46,"She gathered every mortal voice into one.","The ancients called this power the Force of Amina."},
{12,3.75,.52,.58,.94,-.04,-.01,.06,38,53,"With it she drove Hagaraga and all his army","back into Hell."},
{12,3.74,.49,.51,.89,.06,-.06,.21,38,58,"She sealed the gates behind them.","The seal has held to this day."},
{342,4.04,.53,.55,.88,-.17,.05,.25,37,61,"All that spring the living walked the fields,","calling the names of the dead."},
{277,4.35,.48,.49,.93,.12,.06,.12,37,7,"The ferryman never answered. They lit a fire","to guide his soul across the ford."},
{153,4,.37,.57,.73,.18,-.06,-.14,37,5,"The river found a new bed.","Beside it the seven built a village called Mondu."},
{212,4.1,.47,.48,.91,.21,.02,.3,0,8,"From broken swords they cast a bell.","For twelve generations it rang at dusk."},
{150,2.75,.37,.63,.62,.22,.09,.15,0,10,"Last night, when the children of Mondu rang it,",""},
{341,2.35,.54,.56,.73,.14,.03,.17,4,0,"not one cow came home.",""}};
static int stopped,echoRoom;
#include "saga.h"
static void cutTo(int i){
 stopped=0;page=i;age=0;
 if(cuts[i].fx)sound(cuts[i].fx,cuts[i].fx==5?.13:.32);
 if(i==22)sound(41,.38);}
static void movieSound(){
 Cut c=cuts[page];
 loop(0,c.music,stopped?.08:page==28?.14:.52);
 loop(1,c.music==36||c.music==38?7:5,stopped?.01:!page?.12:c.music==36?.13:c.music==38?.12:.04);
 if(stopped)return;
 if(page==22&&age>=2.01&&age-dt<2.01)sound(62,.46);
 if((page==8||page==15||page==16)&&age>=1.35&&age-dt<1.35)sound(12,.36);
 if((page==7||page==15)&&age>=.55&&age-dt<.55)sound(51,.36);
}

