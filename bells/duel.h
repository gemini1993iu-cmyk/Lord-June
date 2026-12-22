// Alden teaches the same timing window the highwayman uses. A held
// shield catches cuts. A fresh parry opens a longer counterattack.
static void practice(int,int);
static void stain(float x,float y){
 int j=wounds++%16;blood[j][0]=x;blood[j][1]=y;
}
static void opening(float seconds,const char *why){
 stagger=seconds;warning=botblade=0;cooldown=.46f;botwalk=0;
 say((char*)why);notice=seconds;
}
static void mechanics(){
 int drill=g.guard==1;
 if(!drill&&!duel&&!won)return;
 parry-=dt;lockout-=dt;roll-=dt;breakTime-=dt;
 if(key[PARRY]&&lockout<=0&&stun<=0&&blade<=0){
  parry=.34f+wardBonus()+.075f*sealed(1)+.09f*(fitted(GUARDIAN)==BUCKLER)+.08f*(fitted(CHARM)==STAR);lockout=.60f;g.face=direction((drill?389:botx)-g.x,(drill?435:boty)-g.y);
  sound(13,.18);
 }
 if(duel&&key[DASH]&&roll<=0&&blade<=0&&stun<=0){
  int dx=down[RIGHT]-down[LEFT],dy=down[DOWN]-down[UP];
  if(!dx&&!dy){dx=(g.x>=botx?1:-1);}
  float k=dx&&dy?.7071:1;
  moveby(48*dx*k,48*dy*k);roll=fitted(CHARM)==JADE?.82:1.18;inv=hi(inv,.26);sound(21,.26);
 }
 if((key[HIT]||(key[SHOOT]&&duel&&fitted(BOW)))&&blade<=0&&post<=0&&stun<=0&&!won&&(!drill||practiced==0||practiced==2)){
  float x=drill?389:botx,y=drill?435:boty;
  shooting=duel&&key[SHOOT]&&fitted(BOW);
  if(shooting||dist(g.x,g.y,x,y)<83)g.face=direction(x-g.x,y-g.y);
  fieldArm=fitted(shooting?BOW:HAND);fieldPower=attackPower(fieldArm);
  blade=.39;post=drill?.49:recovery(fieldArm)*(shooting?1.52-.13*item(fieldArm).speed:.70-.06*item(fieldArm).speed);parry=0;struck=0;walking=0;sound(21+(stepid++&1),.4);
 }
 if(blade>0){
  blade-=dt;
  if(blade<.20&&!struck){
   struck=1;
   float x=drill?389:botx,y=drill?435:boty;
   int reach=drill?59:shooting?item(fieldArm).reach*48:38+item(fieldArm).reach*7;
   if(dist(x,y,g.x,g.y)<=reach&&direction(x-g.x,y-g.y)==g.face){
    hit((g.x+x)*.5,(g.y+y)*.5);
    if(drill){
     practiced++;warning=practiced==1?1.42:0;
    }else if(stagger>0){
     stain(x,y);
     int before=duel;
     duel=hi(0,duel-fieldPower);practice(school(fieldArm),2);
     if(!duel){won=1;sound(39,.37);}
     else if((duel<=12&&before>12)||(duel<=6&&before>6)){
      breakTime=1.55;stagger=0;cooldown=1.36;attackNo=0;
      botx=clamp(botx+(botx<g.x?-67:67),792,1150);
      sound(13,.7);sound(10,.34);
     }else stagger=hi(0,stagger-.16);
    }else if(duel){
     sound(13,.46);moveby((g.x-x)*.16,(g.y-y)*.16);
     say("His guard holds");notice=.32;
    }
   }
  }
 }
 if(won&&blade<=0){won=0;talk(706);return;}
 if(drill){
  if(practiced==3&&blade<=0){practiced=0;talk(202);return;}
  if(practiced==1){
   warning-=dt;
   if(warning<=0){
    if(parry>0&&dist(g.x,g.y,389,435)<=68){hit(389,435);practiced=2;}
    else{sound(22,.28);warning=1.34;}
   }
  }
  return;
 }
 if(!duel)return;
 int phase=duel>12?0:duel>6?1:2;
 float dx=g.x-botx,dy=g.y-boty,d=hi(1,dist(g.x,g.y,botx,boty));
 botwalk=0;
 if(stagger>0){stagger-=dt;return;}
 if(botblade>0){
  botblade-=dt;
  if(botblade<=.20&&!botstruck){
   botstruck=1;
   int caught=d<(attack==1?74:61)&&direction(dx,dy)==botdir&&inv<=0;
   if(!caught){opening(attack==1?1.25:.79,"Missed");return;}
   hit(g.x,g.y);
   if(parry>0){
    practice(WARD,2);sound(12,.6);opening(1.36,"Parried");return;
   }
   if(attack!=1&&down[PARRY]&&fitted(GUARDIAN)&&blade<=0){
    sound(13,.47);opening(fitted(GUARDIAN)==KITE?1.18:.68,"Blocked");return;
   }
   inv=.93;stun=fitted(COAT)==HIDE||fitted(COAT)==PLATE?.07:.17;g.hp=hi(0,g.hp-(attack==1&&fitted(COAT)!=MAIL&&fitted(COAT)!=PLATE?2:1));
   stain(g.x,g.y);moveby(dx/d*20,dy/d*20);
   if(g.hp<=0&&sealed(2)&&!g.boon){g.boon=1;g.hp=1;inv=1.6f;say("The river gives you one last breath");sound(42,.45);}
   if(g.hp<=0){g.hp=g.maxhp;zone(1,467,306,3);talk(707);return;}
  }
  return;
 }
 if(warning>0){
  warning-=dt;
  if(warning<=0){
   if(attack==2){ // check the first swing and retarget for the return cut
    attack=3;warning=.43;botdir=direction(dx,dy);sound(21,.32);return;
   }
   if(attack==1&&d>40){
    float advance=lo(32,d-40);
    botx=clamp(botx+dx/d*advance,773,1169);boty=clamp(boty+dy/d*advance,241,357);
   }
   botblade=.39;cooldown=.91-.16*phase;botstruck=0;sound(22,.41);
  }
  return;
 }
 cooldown-=dt;botdir=direction(dx,dy);
 if(d>40){
  float v=lo(d-40,dt*(75+phase*19));
  botx+=dx/d*v;boty+=dy/d*v;botwalk=1;
 }
 if(d<54&&cooldown<=0){
  const int pattern[][4]={{0,0,1,0},{1,0,1,2},{2,1,2,0}};
  attack=pattern[phase][attackNo++%4];
  warning=(attack==1?1.1:attack==2?.54:.76)-.07*phase;sound(13,.36);
 }
}
