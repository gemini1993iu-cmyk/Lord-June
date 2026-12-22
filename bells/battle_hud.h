// Thin enamel rails share the same labels, focus and targets as input.
static void enamel(int x,int y,int w,int h,U tone,int opacity){
 for(int j=0;j<h;j++){
  float t=(float)j/h;
  U c=j==0?0xa9a6a3:j==h-1?0x020307:mix(tone,0x0a0c15,96+113*smooth(t*1.6));
  if(j==1)c=mix(c,0xeeeeff,46);
  box(x,y+j,w,1,c,opacity);
 }
}
static void battleMeter(int x,int y,int w,int h,float v,U tone,int flip){
 v=clamp(v,0,1);
 int n=roundf(w*v);rect(x-2,y-2,w+4,h+4,0x080811);
 rect(x,y,w,h,0x292834);
 for(int j=0;j<h;j++){
  float t=(float)j/h;
  U c=t<.42?mix(tone,0xffffff,174-280*t):mix(tone,0x0d0823,56+113*t);
  if(j==h-2)c=mix(tone,0xfffffc,43);
  rect(x+(flip?w-n:0),y+j,n,1,c);
 }
}
static void gild(int x,int y,const char *s){title(21,x,y,s,0xffcd65);}
static int rowX(void){return 879;}
static int rowY(void){return 273;}
static int actionFor(int j){return (int[]){HIT,SHOOT,PARRY,DASH,SKIP,ACT}[j];}
static int targetIndex(int i){
 Trial *a=&fight;
 if(a->target>=0&&pack[a->target].hp&&pack[a->target].arrival<=0)return a->target;
 if(a->target!=-2||!g.beastHP)return -1;
 float best=a->wind>0&&a->kind==ERUPT?1000:dist(a->x,a->y,a->bx,a->by);int which=-1;
 for(int j=0;j<packSize(i);j++)if(pack[j].hp&&pack[j].arrival<=0){
  float d=dist(a->x,a->y,pack[j].x,pack[j].y);if(d<best){which=j;best=d;}
 }
 return which;
}
static void encounterFace(int i,int target,int x,int y){
 U *dst=pix;
 if(i<0){
  for(int j=0;j<34;j++)for(int k=0;k<110;k++){
   int u=150+k,v=102+j;
   U a=faces[0].p[v*faces[0].w+u];
   if(a>>24)dst[(y+j)*W+x+k]=inks(a,0,1,u,v);
  }
 }else{
  int h=target>=0?pack[target].art:i==5?6:7;
  int flare=target>=0||i>=4;
  Img m=flare?hunters[h]:fiends;
  int z=flare?192:128;
  int r=flare?6:i*4+2;
  int top=z,bottom=0,left=z,right=0;
  for(int j=0;j<z;j++)for(int k=0;k<z;k++)if((m.p[(r*z+j)*m.w+k]>>24)>150){
   left=lo(k,left);right=hi(k,right);top=lo(j,top);bottom=hi(j,bottom);
  }
  if(bottom>top){
   // Head and shoulders of the whole silhouette, with its proportions kept.
   int sw=right-left+1,sh=hi(1,(bottom-top+1)*.64f);
   float k=lo(110.f/sw,40.f/sh);
   int dw=hi(1,sw*k),dh=hi(1,sh*k);
   sprite(m,x+(110-dw)/2,y-4+(40-dh),dw,dh,left,r*z+top,sw,sh,0,0);
  }
 }
 for(int k=0;k<14;k++){
  box(x+k,y,1,34,0x10121a,191-13*k);box(x+109-k,y,1,34,0x10121a,191-13*k);
 }
}
static void commands(int i){
 Trial *a=&fight;
 int x=rowX(),y=rowY();
 const char *buttons[]={"Space","B","F","Shift","Q","E"};
 const char *names[]={"Strike","Loose arrow","Parry","Evade","Cordial","Bell of Amina"};
 int icons[]={heldArt(),fitted(BOW)?item(fitted(BOW)).art:33,shieldArt()<0?26:shieldArt(),50,0,48};
 float cool[]={post/.64f,fitted(BOW)?post/1.12f:1,lockout/.66f,roll/.97f,!g.potion,1-a->focus/3.f};
 // Fade the rows when a fighter crosses under the rail. Focus restores command contrast.
 int occluded=(bx(a->x)>x-48&&by(a->y)>y-4&&by(a->y)<y+286)||(bx(a->bx)>x-94&&by(a->by)>y-22&&by(a->by)<y+306);
 for(int k=0;k<packSize(i);k++)if(pack[k].hp&&bx(pack[k].x)>x-38&&by(pack[k].y)>y&&by(pack[k].y)<y+278)occluded=1;
 static U cache[293*232];
 if(occluded)for(int k=0;k<232;k++)memcpy(cache+293*k,pix+(y-26+k)*W+x-20,293*4);
 box(x,y-22,W-x,21,0x0c0a19,135);gild(x+76,y-11,"Commands");gild(1114,y-11,"AP");
 for(int j=0;j<6;j++){
  int v=y+j*33,sel=j==a->command;
  enamel(x,v,W-x,31,sel?0x2878a8:0x343142,sel?238:204);
  if(sel){
   for(int k=0;k<9;k++)rect(x-13+k,v+6+k,2,19-2*k,mix(0xf2bd55,0xfffff7,22*k));
   box(x,v+28,W-x,1,0x9ad7fc,193);
  }
  enamel(x+4,v+2,28,27,0xb63137,250);
  if(j!=5)icon(icons[j],x+18,v+15,26);
  else{Img b=exhibit[12];sprite(b,x+7,v+4,22,22,0,0,b.w,b.h,0,0);}
  U c=cool[j]>0?0xb3b0b9:0xfffaf1;
  text(20,x+39,v+15,names[j],c);
  title(21,x+178,v+15,buttons[j],GOLD);
  title(20,1114,v+15,j==5?"3":"0",c);
  if(cool[j]>0)rect(x+4,v+28,lo(1,cool[j])*253,2,0x937968);
 }
 if(occluded)for(int k=0;k<232;k++)for(int j=0;j<293;j++){
  U *p=pix+(y-26+k)*W+x-20+j;
  // Only the portion of the individual row over a moving body fades away.
  int local=256;
  for(int r=-2;r<PACK_MAX;r++){
   if(r>=0&&(!pack[r].hp||pack[r].arrival>0))continue;
   float dx=x-20+j-bx(r==-2?a->x:r==-1?a->bx:pack[r].x);
   float dy=y-26+k+55-by(r==-2?a->y:r==-1?a->by:pack[r].y);
   local=lo(local,clamp((sq(dx)+sq(dy)*.74f-(r==-1?6500:3300))*.045f,0,256));
  }
  *p=mix(cache[k*293+j],*p,local);
 }
}
static void trialHUD(int i){
 Trial *a=&fight;char t[128];int target=targetIndex(i);
 const char *name=target<0?below[i].enemy:species[pack[target].art];
 const U blue=0x0588ff,red=0xef2922;
 fog(0,108,0x080b14,150,1);
 enamel(0,14,W,36,0x23243b,206);
 box(46,3,132,19,0x121220,225);gild(112,13,"Information");
 if(notice>0)snprintf(t,sizeof t,"%s",toast);
 else if(a->swallowed>0)sprintf(t,"Goramad has swallowed June.");
 else if(a->finish>0)sprintf(t,"%s falls.",below[i].enemy);
 else if(a->phaseTime>0)sprintf(t,"%s calls the guard.",below[i].enemy);
 else if(a->wind>0&&a->kind==ERUPT)sprintf(t,"The gravel stirs.");
 else if(a->wind>0||a->fx>0)sprintf(t,"%s   /   %s",below[i].enemy,rites[a->kind]);
 else if(skillFlash>0)sprintf(t,"%s  /  Rank %d",schoolName[raisedSchool],gradeOf(raisedSchool));
 else if(a->command==1&&fitted(BOW))sprintf(t,"Loose an arrow with the %s.",item(fitted(BOW)).name);
 else if(a->command>=2)sprintf(t,"%s",(const char*[]){"","","Turn aside a blow.","Step out of reach.","Drink a cordial.","Sound the Bell of Amina."}[a->command]);
 else sprintf(t,"Attack with the %s.",item(blade>0&&!shooting?a->attackId:fitted(HAND)).name);
 text(23,58,32,t,0xfff8ef);
 sprintf(t,"%s    /    %s",below[i].roman,places[34+i]);
 text(20,W-len(20,t)-43,32,t,CREAM);
 // Morale tracks the balance of remaining life plus unbroken momentum.
 float morale=.5f+.31f*(g.hp/(float)g.maxhp-g.beastHP/(float)below[i].hp)+.012*lo(10,a->combo);
 int mid=182+(int)(clamp(morale,.16,.84)*788);
 box(0,62,W,21,0x050410,192);
 battleMeter(180,67,mid-180,10,1,blue,0);battleMeter(mid,67,972-mid,10,1,red,1);
 title(19,102,70,"June",0xe0f4ff);title(len(19,name)>165?23:19,1064,70,name,0xffe2d8);
 diamond(mid,72,19,0x110c16);diamond(mid,72,17,GOLD);diamond(mid,72,15,0x563322);
 sparkle(mid,72,11,GOLD);sparkle(mid,72,6,MILK);gild(mid,98,"Morale");
 // The compass shows positions only. No attack geometry is displayed.
 int u=1065,v=161;
 box(u-58,v-55,116,110,0x080812,147);
 box(u-55,v,111,1,0x91c2cd,66);box(u,v-52,1,105,0x91c2cd,66);
 for(int j=-1;j<packSize(i);j++){
  if(j>=0&&(!pack[j].hp||pack[j].arrival>0))continue;
  if(j<0&&a->wind>0&&a->kind==ERUPT)continue;
  int x=u+.24*(j<0?a->bx:pack[j].x),y=v+.23*(j<0?a->by:pack[j].y);
  glow(x,y,j<0?14:9,red,180);diamond(x,y,j<0?4:3,j==target?GOLD:0xff6341);
 }
 int x=u+a->x*.24,y=v+a->y*.23;
 glow(x,y,15,0x26faff,174);diamond(x,y,4,0xa3ffff);
 if(a->combo>0){
  sprintf(t,"%d",a->combo);title(22,923,137,t,0xfff7dc);gild(937,161,"Chain");
  battleMeter(871,178,105,3,a->chain/2.65f,0xffc257,0);
 }
 commands(i);
 fog(548,100,0x060511,127,0);
 gild(89,559,"Active");gild(1060,559,"Target");
 enamel(0,570,356,44,0x254795,238);enamel(796,570,356,44,0x822121,238);
 enamel(0,615,356,31,0x222336,210);enamel(796,615,356,31,0x252032,210);
 encounterFace(-1,-1,10,575);encounterFace(i,target,1032,575);
 gild(139,582,"HP");gild(139,601,"AP");gild(1013,582,"HP");
 battleMeter(160,577,125,10,g.hp/(float)g.maxhp,blue,0);
 battleMeter(160,598,125,7,a->focus/3.f,0xe5a733,0);
 int hp=target<0?g.beastHP:pack[target].hp,max=target<0?below[i].hp:guardHP(i);
 battleMeter(871,577,123,10,hp/(float)max,red,1);
 sprintf(t,"%d / %d",hp,max);title(20,833,583,t,MILK);
 sprintf(t,"%d / %d",g.hp,g.maxhp);title(20,320,582,t,MILK);
 sprintf(t,"%d / 3",a->focus);title(20,320,601,t,GOLD);
 text(21,883,601,a->target==-2?"Auto":"Locked",CREAM);
 sprintf(t,"June     Lv %d",caveRank());text(20,17,630,t,MILK);
 sprintf(t,"%d cordials",g.potion);text(20,244,630,t,CREAM);
 sprintf(t,"%s     Lv %d",name,levelAt(i)-(target>=0));text(20,812,630,t,MILK);
 if(a->run>0)battleMeter(452,622,248,6,a->run/.9f,GOLD,0);
 else title(20,576,628,"C  Target     V  Focus     I  Gear     R  Retreat",MILK);
}
