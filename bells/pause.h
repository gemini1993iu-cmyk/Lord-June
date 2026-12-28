// The arc is shared by the labels, illuminated stops and mouse hit tests.
// Pages use their own selection. The dialogue cursor is never a save slot.
enum {P_HOME,P_BOOK,P_WRITE,P_READ,P_SETTINGS,P_CONFIRM};
enum {GO_ON,BAG,BOOK,WRITE,READ,SETTINGS,TITLE_SCREEN,EXIT_GAME};
enum {OVERWRITE,RESTORE,RETURN_TITLE,END_GAME,RETRY};
typedef struct {
 int panel,row,origin,confirm,slot,fromRow,fromPanel,fromPack,backdrop;
 int status[4];
 Save record[4];
 float needle,elapsed,feedback;
 const char *message;
} PauseMenu;
static PauseMenu pm;
static int freezePack,requestScreen;
static const char *goal(void);
static void titlepage(void);
static const char *areaName(int z){
 switch(z){
 case 4:return "Brass Hart Attic";
 case 5:return "High Gallery";
 case 6:return "Royal Archives";
 case 7:return "The Chapel";
 case 8:return "Castle Kitchen";
 case 9:return "Castle Forge";
 case 10:return "Aster";
 case 11:return "The East Gate";
 case 12:return "Crown Landing";
 case 13:return "Lower Court";
 case 24:return "Castle Infirmary";
 case 25:return "Rose Chamber";
 case 26:return "Loft Chamber";
 case 27:return "Pilgrim Chamber";
 default:return places[z];
 }
}
static int danger(){return duel||won||g.guard==1;}
static int pauseCount(){
 return (int[]){8,8,4,5,7,2}[pm.panel];
}
static int pauseY(int row){
 return 177+57*row;
}
static float trackX(float y){
 return 619.f-sqrtf(484*484-sq(y-342));
}
static int pauseEnd(int row){return (int)trackX(pauseY(row))+364;}
static void pauseFeedback(const char *s){
 pm.message=s;pm.feedback=2.3f;
}
static void readSlots(){
 for(int i=0;i<4;i++)pm.status[i]=readRecord(i,&pm.record[i]);
}
static void showPanel(int pageId,int row){
 pm.panel=pageId;pm.row=row;pm.feedback=0;
 if(pageId==P_READ||pageId==P_WRITE)readSlots();
}
static void pauseOpen(int fromPack){
 pm=(PauseMenu){0};
 pm.fromPack=fromPack;menu=1;
 showPanel(fromPack?P_BOOK:P_HOME,0);pm.needle=pauseY(0);
 sound(15,.15);
}
static void toPack(int fromPause){
 menu=2;freezePack=fromPause;resetPack();choice=0;received=0;sound(15,.19);
}
static void resumeWorld(){
 menu=0;choice=0;freezePack=0;sound(18,.067);
}
static void pauseBack(){
 if(pm.panel==P_CONFIRM)showPanel(pm.fromPanel,pm.fromRow);
 else if(pm.panel==P_HOME)resumeWorld();
 else if(pm.fromPack){toPack(freezePack);pm.fromPack=0;}
 else showPanel(P_HOME,pm.origin);
}
static void confirmPause(int what,int slot){
 pm.confirm=what;pm.slot=slot;
 pm.fromPanel=pm.panel;pm.fromRow=pm.row;
 showPanel(P_CONFIRM,0);
}
static void manualSave(int slot){
 int ok=storeRecord(slot,&g);readSlots();
 pauseFeedback(ok?"Progress saved.":"Could not save. Check free disk space.");
 sound(ok?39:16,ok?.17:.12);
}
static void applyConfirmation(){
 switch(pm.confirm){
 case OVERWRITE:showPanel(P_WRITE,pm.fromRow);manualSave(pm.slot);return;
 case RETRY:case RESTORE:{
  Save s;
  if(readRecord(pm.slot,&s)!=1){pauseBack();pauseFeedback("Could not read this save.");return;}
  g=s;duel=won=0;freezePack=0;
  play(0);sound(15,.22);return;
 }
 case RETURN_TITLE:case END_GAME:
  if(danger()){
   if(!save(0)){pauseFeedback("The checkpoint is unavailable.");return;}
  }else if(!save(1)){pauseFeedback("Could not save. Check free disk space.");return;}
  if(pm.confirm==RETURN_TITLE)titlepage();else quit=1;
 }
}
static void pausePoint(int x,int y,int click){
 if(menu!=1||x<0||x>=W||y<0||y>=H)return;
 int r=(y-pauseY(0)+28)/57;
 if(r<0||r>=pauseCount()||abs(y-pauseY(r))>24||x>pauseEnd(r))return;
 if(r!=pm.row){pm.row=r;pm.feedback=0;sound(18,.045);}
 if(click&&pm.panel==P_SETTINGS&&r<3&&x>=pauseEnd(r)-116&&x<pauseEnd(r)-26){
  volume[r]=(x-pauseEnd(r)+116)/18;sound(18,.09);return;
 }
 if(click)key[ACT]=1;
}
static void pauseInput(){
 pm.elapsed+=dt;pm.feedback-=dt;
 if(key[ESC]){pauseBack();return;}
 if(key[TAB]){resumeWorld();return;}
 if(key[PACK]&&pm.panel==P_HOME){pm.row=pm.origin=BAG;toPack(1);return;}
 int dy=key[DOWN]-key[UP],dx=key[RIGHT]-key[LEFT];
 if(!dy&&pm.panel!=P_SETTINGS)dy=dx;
 if(dy){
  pm.row=(pm.row+dy+pauseCount())%pauseCount();
  pm.feedback=0;sound(18,.07);
 }
 int r=pm.row;
 pm.needle+=(pauseY(r)-pm.needle)*(1-expf(-dt*18));
 if(pm.panel==P_SETTINGS&&r<3&&(dx||key[ACT])){
  volume[r]=dx?clamp(volume[r]+dx,0,4):(volume[r]+1)%5;
  sound(18,.09);return;
 }
 if(pm.panel==P_SETTINGS&&dx&&(r==3||r==4))key[ACT]=1;
 if(!key[ACT])return;
 sound(18,.086);
 if(pm.panel==P_CONFIRM){
  if(!r)pauseBack();else applyConfirmation();
 }else if(pm.panel==P_HOME){
  pm.origin=r;
  switch(r){
  case GO_ON:resumeWorld();break;
  case BAG:toPack(1);break;
  case BOOK:showPanel(P_BOOK,0);break;
  case WRITE:if(danger())confirmPause(RETRY,0);else showPanel(P_WRITE,0);break;
  case READ:showPanel(P_READ,0);break;
  case SETTINGS:showPanel(P_SETTINGS,0);break;
  case TITLE_SCREEN:confirmPause(RETURN_TITLE,0);break;
  case EXIT_GAME:confirmPause(END_GAME,0);break;
  }
 }else if(r==pauseCount()-1)pauseBack();
 else if(pm.panel==P_WRITE){
  int slot=r+1;
  if(pm.status[slot])confirmPause(OVERWRITE,slot);else manualSave(slot);
 }else if(pm.panel==P_READ){
  if(pm.status[r]==1)confirmPause(RESTORE,r);
  else pauseFeedback(pm.status[r]?"This save cannot be read.":"This slot is empty.");
 }else if(pm.panel==P_SETTINGS){
  if(r==3)muted=!muted;
  if(r==4)requestScreen=1;
  if(r==5)pauseFeedback("Use the arrow keys to choose an option.");
 }else if(pm.panel==P_BOOK)pauseBack();
}
static const char *pauseLabel(int row){
 static const char *home[]={"Resume","Inventory","Journal","Save","Load","Options","Title Screen","Quit Game"};
 static const char *book[]={"The Missing Herd","Castle Errands","Findings","Master Orin","Sister Linnet","Bess","Hobb","Back"};
 static const char *settings[]={"Music","Ambience","Effects","Mute","Full Screen","Controls","Back"};
 static const char *slots[]={"Autosave","Slot I","Slot II","Slot III","Back"};
 static const char *confirm[]={"Overwrite","Load Game","Title Screen","Quit Game","Retry"};
 switch(pm.panel){
 case P_BOOK:return book[row];
 case P_SETTINGS:return settings[row];
 case P_WRITE:return slots[row+1];
 case P_READ:return slots[row];
 case P_CONFIRM:return row?confirm[pm.confirm]:"Cancel";
 default:return row==WRITE&&danger()?"Retry":home[row];
 }
}
static const char *pauseHint(){
 static const char *notes[]={"Return to the adventure.","Inspect items and change equipment.","Review your errands and discoveries.","Keep a record of your journey.","Return to a saved moment.","Adjust the sound and display.","Return to the title screen.","Close the game."};
 if(pm.feedback>0)return pm.message;
 if(pm.panel==P_CONFIRM){
  if(pm.confirm==OVERWRITE)return "Replace the existing save?";
  if(pm.confirm==RESTORE)return "Load this save and leave the present?";
  if(pm.confirm==RETRY)return "Return to the last checkpoint?";
  if(danger())return "Leave combat? The last checkpoint stays.";
  return pm.confirm==END_GAME?"Save progress and quit the game?":"Save and return to the title screen?";
 }
 if(pm.panel==P_HOME)return pm.row==WRITE&&danger()?"Return to the last safe checkpoint.":notes[pm.row];
 if(pm.row==pauseCount()-1)return "Return to the previous menu.";
 if(pm.panel==P_SETTINGS)return pm.row==5?"Arrow keys also move June. Enter also confirms.":pm.row<3?"Left and right adjust the volume.":"Select to switch on or off.";
 if(pm.panel==P_BOOK)return "Select to return to the previous menu.";
 if(pm.panel==P_WRITE)return pm.status[pm.row+1]?"Select to replace this save.":"Save progress in this slot.";
 return pm.status[pm.row]==1?"Select to load this save.":pm.status[pm.row]?"This save cannot be read.":"This slot is empty.";
}
static void returnFromPack(int journal){
 if(journal){pauseOpen(1);return;}
 if(freezePack){menu=1;pm.origin=BAG;showPanel(P_HOME,BAG);pm.backdrop=0;pm.needle=pauseY(BAG);freezePack=0;}
 else menu=choice=0;
}
