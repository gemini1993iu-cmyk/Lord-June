// A single weighted draw per kill. The table gives the first roll of each
// band out of a million. Rare material is more frequent in the deep.
static const struct {const char *grade,*name,*story;int price;U colour;} lot[]={
 {"Common","Gnawed tooth","A child's tooth inside the root. Maud will pay to have it buried.",1,0xdad4c2},
 {"Uncommon","Marrow salt","Dried in a silver pan. A pinch on the tongue brings back a dead man's last taste.",3,0x8ed89c},
 {"Rare","Widow's glass","Hold it up to a corpse and watch the lungs fill.",10,0x80c9ff},
 {"Legendary","Saint's sinew","The cord draws tight whenever a priest tells a lie.",68,0xffb666},
 {"Godlevel","Blood of Omnia","Still warm. If the Goddess bled here, whose blood did they seal beneath the hill?",480,0xff8188}
};
static int trophyBand(int level,int boss,unsigned roll){
 static const unsigned cut[][4]={{830000,982000,999500,999999},{752000,967000,998500,999995},
 {690000,944000,996000,999980},{300000,722000,982000,999500}};
 const unsigned *w=cut[boss?3:level>=6?2:level>=3?1:0];
 return (roll>=w[0])+(roll>=w[1])+(roll>=w[2])+(roll>=w[3]);
}
static int takeTrophy(int level,int boss){
 if(!g.fortune)g.fortune=(unsigned)time(NULL)^0xa91cd2e7u;
 do g.fortune=g.fortune*1664525u+1013904223u;while(g.fortune>=4294000000u);
 int tier=trophyBand(level,boss,g.fortune%1000000);
 if(g.trophies[tier]==65535)return -1;
 g.trophies[tier]++;
 return tier;
}
static int guildRow,guildUnits,confirmTrophy;
static char guildWord[132];
static int byBroker(void){return g.zone==HALL&&dist(g.x,g.y,310,212)<103;}
static void openTrophies(void){
 menu=TROPHY_BAG;guildRow=0;guildUnits=1;confirmTrophy=0;guildWord[0]=0;
 each(j,lot)if(g.trophies[j]){guildRow=j;break;}
}
static void openGuild(void){
 menu=GUILD_TRADE;walking=0;guildRow=confirmTrophy=0;guildUnits=1;
 each(j,lot)if(g.trophies[j]){guildRow=j;break;}
 strcpy(guildWord,g.readTithe?"Back from the river? Keep the wet ones off my scales.":"My son drowned here. I bought his teeth back from a hunter.");
 g.readTithe=1;sound(18,.18);
}
static void guildInput(void){
 if(menu==TROPHY_BAG){
  if(key[ESC]||key[FOCUS]||key[PACK]||key[TAB])menu=2;
  else guildRow=(guildRow+5+key[DOWN]-key[UP])%5;
  return;
 }
 if(key[ESC]||key[TAB]){
  if(confirmTrophy){confirmTrophy=0;return;}
  menu=0;save(1);return;
 }
 int dy=key[DOWN]-key[UP],dx=key[RIGHT]-key[LEFT];
 if(dy||dx||key[HIT]){
  if(dy){guildRow=(guildRow+dy+5)%5;guildUnits=1;}
  int total=g.trophies[guildRow];
  guildUnits=clamp(key[HIT]?total:guildUnits+dx,1,hi(1,total));
  confirmTrophy=0;guildWord[0]=0;sound(16,.13);return;
 }
 if(!key[ACT])return;
 int amount=guildUnits*lot[guildRow].price;
 if(g.trophies[guildRow]<guildUnits){strcpy(guildWord,"Bring me a specimen first.");return;}
 if(g.copper+amount>9999){strcpy(guildWord,"Your purse will not hold that much. Try a smaller lot.");return;}
 if(!confirmTrophy){confirmTrophy=1;sound(16,.19);return;}
 g.trophies[guildRow]-=guildUnits;g.copper+=amount;
 sprintf(guildWord,"Paid %s. Let the dead keep the rest.",money(amount));
 guildUnits=1;confirmTrophy=0;sound(39,.3);save(1);
}
static void guildClick(int x,int y){
 if(x>=128&&x<633&&y>=195&&y<495){
  guildRow=(y-195)/60;guildUnits=1;confirmTrophy=0;guildWord[0]=0;
 }
 if(y>=434&&y<483&&x>660&&x<1010)key[x<760?LEFT:x>910?RIGHT:HIT]=1;
 if(y>=502&&y<560&&x>663&&x<1008)key[ACT]=1;
 if(x>=970&&y<133)key[ESC]=1;
}
