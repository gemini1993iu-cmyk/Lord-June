static int gateNear(){
 if(g.zone!=5||g.y>218)return -1;
 for(int i=0;i<6;i++)if(fabsf(g.x-122-220*i)<56)return i;
 return -1;
}
static int gates[]={4,6,0,7,8,9};
static int travel(int z){
 int i=gateNear();
 if(i>=0&&key[ACT]){sound(56,.25);if(i==2)zone(0,352,517,0);else zone(gates[i],320,348,0);return 1;}
 if(z==0&&g.y>564&&g.guard==1){g.y=561;say("Finish the lesson with Sir Alden");return 1;}
 if((z==0&&g.y>564)||(z>=4&&z<=9&&z!=5&&g.y>392)){
  for(i=0;i<6;i++)if(gates[i]==z)break;
  zone(5,122+220*i,208,2);sound(56,.19);return 1;}
 if(z==5&&g.y>483){
 if(fabsf(g.x-562)>61){g.y=482;say("The stair is on the red carpet below the King's Hall");return 1;}
 zone(10,47,349,3);sound(56,.25);return 1;}
 if(z==10&&g.x<22){zone(5,562,439,0);return 1;}
 if(z==10&&g.x>1763){zone(11,52,348,3);return 1;}
 if(z==11&&g.x<21){zone(10,1718,349,1);return 1;}
 if(z==11&&g.x>780){
 if(g.pass!=3){g.x=778;say(g.pass==1?"Speak to Hugh by the last pillar":"Captain Brann must inspect thy writ");return 1;}
 zone(1,59,304,3);return 1;}
 return 0;
}
static void sing(){
 const int notes[]={0,2,3,1};
 if(dialog==818){
 if(since>.32+melody*.58&&melody<4){sound(42+melody,.49);melody++;}
 if(since>3.36){melody=0;dialog=819;since=0;}return;}
 if(key[ESC]){closeTalk();return;}
 each(i,notes)if(key[i]){
 int note=0;while(notes[note]!=i)note++;
 sound(42+note,.48);
 if(i==notes[melody])melody++;else{dialog=821;choice=0;since=0;return;}
 if(melody>=4){dialog=820;since=0;}return;}
}

