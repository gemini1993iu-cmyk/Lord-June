// Every threshold is an interaction, including return journeys. Enter and E
// map to the same rising edge. No position check can cause travel by itself.
typedef struct {int from,x,y,to,u,v,dir;const char *label;} Passage;
static const Passage doors[]={
 {4,320,421,17,123,210,2,"Down to the Brass Hart"},
 {5,160,132,24,320,333,0,"Castle infirmary"},
 {5,736,132,6,336,383,0,"Royal archives"},
 {6,336,453,5,736,211,2,"Leave for the high gallery"},
 {5,448,404,12,448,231,2,"Descend to the Crown landing"},
 {12,448,155,5,448,308,0,"Climb to the high gallery"},
 {12,176,132,0,352,509,0,"The King's Hall"},
 {0,352,581,12,176,218,2,"Leave for the Crown landing"},
 {12,720,132,7,320,418,0,"The chapel"},
 {7,320,485,12,720,220,2,"Leave for the Crown landing"},
 {12,448,457,13,448,238,2,"Descend to the lower court"},
 {13,448,155,12,448,334,0,"Climb to the Crown landing"},
 {13,176,132,8,352,345,0,"Castle kitchen"},
 {8,352,421,13,176,215,2,"Leave for the lower court"},
 {13,720,132,9,320,345,0,"The forge"},
 {9,320,421,13,720,217,2,"Leave for the lower court"},
 {13,448,453,10,87,323,3,"Market steps to Aster"},
 {10,18,323,13,448,361,0,"Castle gate"},
 {10,1774,323,11,83,349,3,"East gate"},
 {11,18,349,10,1705,318,1,"Aster market"},
 {11,814,349,1,86,306,3,"The King's Way"},
 {1,18,304,11,747,351,1,"Return to the city"},
 {1,1390,304,REACH,82,304,3,"The Drowned Reach"},
 {2,18,339,REACH,1323,304,1,"The Drowned Reach"},
 {2,1200,351,3,400,642,0,"Climb to Lorkarada"},
 {3,400,709,2,1121,349,1,"Return to Mondu"},
 {10,170,701,14,320,333,0,"Enter Moon Apothecary"},
 {14,320,422,10,170,782,2,"Return to Aster"},
 {10,529,701,15,320,333,0,"Enter Royal Forge"},
 {15,320,422,10,529,782,2,"Return to Aster"},
 {10,874,701,16,320,333,0,"Enter Silk House"},
 {16,320,422,10,874,782,2,"Return to Aster"},
 {10,1370,701,17,320,333,0,"Brass Hart   /   From 4 copper"},
 {17,320,422,10,1370,782,2,"Return to Aster"},
 {10,1644,701,18,320,333,0,"Enter West Armoury"},
 {18,320,422,10,1644,782,2,"Return to Aster"},
 {2,148,701,19,320,333,0,"Enter Hedge Remedies"},
 {19,320,422,2,148,782,2,"Return to Mondu"},
 {2,481,701,20,320,333,0,"Enter Village Forge"},
 {20,320,422,2,481,782,2,"Return to Mondu"},
 {2,630,701,21,320,333,0,"Enter Wool & Linen"},
 {21,320,422,2,630,782,2,"Return to Mondu"},
 {2,902,701,22,320,333,0,"Grey Mare   /   From 2 copper"},
 {22,320,422,2,902,782,2,"Return to Mondu"},
 {2,1072,701,23,320,333,0,"Enter Oak & Iron"},
 {23,320,422,2,1072,782,2,"Return to Mondu"},
 {17,123,132,4,320,346,0,"Rented attic"},
 {17,515,132,25,320,333,0,"Rose chamber"},
 {22,123,132,26,320,333,0,"Loft chamber"},
 {22,515,132,27,320,333,0,"Pilgrim chamber"},
 {24,320,422,5,160,209,2,"High gallery"},
 {25,320,422,17,515,210,2,"Brass Hart reception"},
 {26,320,422,22,123,210,2,"Grey Mare reception"},
 {27,320,422,22,515,210,2,"Grey Mare reception"},
 {REACH,18,304,1,1323,304,1,"The King's Way"},
 {REACH,1390,304,2,89,346,3,"Mondu"},
 {REACH,241,233,HALL,320,352,0,"Merchants' Guild"},
 {HALL,320,422,REACH,241,302,2,"The Drowned Reach"}
};
static int gateNear(){
 each(i,doors){
  Passage a=doors[i];if(a.from!=g.zone)continue;
  int side=a.x<=20||a.x>=maps[g.zone].w-20;
  if(fabsf(g.x-a.x)<(side?44:54)&&fabsf(g.y-a.y)<(side?183:a.x==448&&a.y==155?68:60))return i;
 }
 return -1;
}
static int travel(int z){
 int i=gateNear();if(i<0||!key[ACT]||blade>0)return 0;
 Passage a=doors[i];
 if(z==10&&a.to==13&&!g.leave){courtTalk(AT_PORTCULLIS,98);return 1;}
 if(!palaceAllowed(&g,a.to)){refuse(a.to);return 1;}
 if((z==10&&a.to==17)||(z==2&&a.to==22)){talk(a.to==17?930:931);return 1;}
 if(!lodgingAllowed(&g,a.to)){say("Locked. Your key does not fit this door.");return 1;}
 if((z==17&&a.to==10)||(z==22&&a.to==2))g.roomKey=0;
 if(z==0&&g.guard==1){say("Finish the lesson with Sir Alden");return 1;}
 if(z==11&&a.to==1&&(!g.mission||g.guard!=2||g.pass!=3)){say(g.pass==1?"Speak with Hugh by the gate":"Show your writ to Captain Brann");return 1;}
 if(z==2&&a.to==3&&g.mission<3){say("Hear Chief Kirodu by the village well first");return 1;}
 if(z==REACH&&a.to==2&&g.mission<2)g.mission=2;
 zone(a.to,a.u,a.v,a.dir);
 if((z==12&&a.to>=5&&a.to!=7)||(a.to==12&&(z==5||z==13)))sound(75,.56);
 else if(z==11||a.to==11)sound(96,.31);
 else if(a.to>=14||z>=4||!z)sound(56,.27);
 else sound(87,.39);
 if(z==1&&a.to==11&&g.pass==3)talk(23);
 return 1;
}
static void sing(){
 const int notes[]={0,2,3,1};
 if(key[ESC]){closeTalk();return;}
 if(dialog==818){
 if(since>.32+melody*.58&&melody<4){sound(42+melody,.49);melody++;}
 if(since>3.36){melody=0;dialog=819;since=0;}return;}
 each(i,notes)if(key[i]){
 int note=0;while(notes[note]!=i)note++;
 sound(42+note,.48);
 if(i==notes[melody])melody++;else{dialog=821;choice=0;since=0;return;}
 if(melody>=4){dialog=820;since=0;}return;}
}
