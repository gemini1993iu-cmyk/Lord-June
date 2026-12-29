// Keep aliases independent. An auto-repeat after focus is regained must not
// relatch movement or perform a purchase. WM_CHAR handles text separately.
static byte physical[256],held[KEYS];
static void clearControls(){
 memset(physical,0,sizeof physical);memset(held,0,sizeof held);memset(down,0,sizeof down);memset(key,0,sizeof key);
}
static void binding(int vk,int action,int press,int repeated){
 if((unsigned)vk>=countof(physical)||(unsigned)action>=KEYS)return;
 if(press){
  if(physical[vk]||repeated)return;
  physical[vk]=action+1;
  if(!down[action])key[action]=1;
  held[action]++;down[action]=1;
 }else if(physical[vk]){
  int j=physical[vk]-1;physical[vk]=0;down[j]=--held[j]!=0;
 }
}
static void pointControl(int x,int y,int click){
 if(x<0||x>=W||y<0||y>=H)return;
 if(mode==TALE&&click){
  if(!page&&confirmDeep){
   if(y>=513&&y<560&&x>=440&&x<=785)key[x<620?ACT:ESC]=1;
   return;
  }
  if(!page){
   if(x<350||x>802||y<450||y>=450+42*(2+hasSave))return;
   choice=(y-450)/42;
  }
  key[ACT]=1;return;
 }
 if(mode!=GAME)return;
 if(menu==GUILD_TRADE||menu==TROPHY_BAG){if(click)guildClick(x,y);return;}
 if(viewCargo()||(atCounter()&&(sheet==STOCK||sheet==TRADE_BAG))){if(click)counterPoint(x,y);return;}
 if((dialog||(menu==4&&tending<0))&&paintedDialog==dialog&&answerCount&&!key[ACT]){
  for(int i=0;i<answerCount;i++){
   AnswerRect a=answers[i];
   if(x>=a.x&&x<a.x+a.w&&y>=a.y&&y<a.y+a.h){choice=i;if(click)key[ACT]=1;return;}
  }
  return;
 }
 if(menu>=8&&click){deepClick(x,y);return;}
 if(menu==1){if(!key[ACT])pausePoint(x,y,click);return;}
 if(!click)return;
 if(menu==2||trading()){packClick(x,y);return;}
 if(menu==4){tendClick(x,y);return;}
 if(menu>=5&&menu<=7){traceClick(x,y);return;}
 if(menu==3){
  if(y>=355&&y<444&&x>=162&&x<990&&(x-162)%84<72)key[NOTE+(x-162)/84]=1;
  if(y>=516&&y<=563&&x>=220&&x<=930)key[x<576?HIT:ESC]=1;
  return;
 }
 if(!menu&&underground(g.zone)&&pit.fighting){
  if(x>=rowX()&&y>=rowY()&&y<rowY()+198){
   int j=(y-rowY())/33;fight.command=j;key[actionFor(j)]=1;
  }else{
   float best=96;int lock=-2;
   for(int j=-1;j<packSize(g.zone-34);j++){
    if(j>=0&&(!pack[j].hp||pack[j].arrival>0))continue;
    float d=dist(x,y,bx(j<0?fight.bx:pack[j].x),by(j<0?fight.by:pack[j].y)-(j<0?66:43));
    if(d<best){best=d;lock=j;}
   }
   fight.target=lock;
  }
  return;
 }
 if(!dialog||dialog!=paintedDialog)return;
 if(dialog==818)return;
 if(dialog==819||dialog==LUTE_KEYS){
  int lute=dialog==LUTE_KEYS;
  int dx=x-(lute?328:352),w=lute?125:112;
  if(y>=(lute?437:485)&&y<=(lute?527:593)&&dx>=0&&dx<4*w)
   key[((int[]){UP,LEFT,RIGHT,DOWN})[dx/w]]=1;
  return;
 }
 if(!answerCount&&!atCounter())key[ACT]=1;
}
