// The 2.8 binary layout remains the prefix of a 4.1 record. Slot zero is Continue. A failed
// read must never replace the live character, even in a confirmation menu.
_Static_assert(offsetof(Save,glyphs)==516,"Leave the 4.1 save prefix intact");
static int validPetLetter(int c){
 return (c>='A'&&c<='Z')||(c>='a'&&c<='z')||c==' '||c=='-'||c==39;
}
static int validRecord(const Save *s){
 if(s->huntXP>999999||s->readTithe>1||s->readBank>1)return 0;
 if(s->leave>1||(s->roomKey&&s->roomKey!=4&&(s->roomKey<25||s->roomKey>27)))return 0;
 if(s->jobs>15||s->duty>3||(s->jobs==15&&s->duty))return 0;
 if(s->judgements>>(s->jobs+(s->duty==2)))return 0;
 if(s->duty&&(s->mission||s->guard))return 0;
 each(i,s->cargo)if(s->cargo[i]>countof(goods))return 0;
 if(s->parcel>countof(goods)||s->drop>10||!!s->drop!=!!s->parcel)return 0;
 if(s->parcel&&s->drop-1==(s->parcel-1)/64)return 0;
 if(s->coffers>>12)return 0;
 each(i,s->practice)if(s->practice[i]>54)return 0;
 for(int i=0;i<5;i++)if(s->cleared[i]>>(17+3*i))return 0;
 if(s->zone>=34&&s->zone<40&&s->hunted!=s->cleared[s->zone-34])return 0;
 if((s->finds[1]&0xffff0000u)||s->soulLaw>3||s->hollows>63||s->boon>1||s->moth>1||(s->moth&&!pipTrail(s)))return 0;
 if((s->glyphs|s->bones|s->hoard|s->slain|s->solved)>63u||(unsigned)s->finished>2||s->briefed>1||(unsigned)s->beastHP>120)return 0;
 if(s->spoils>6||s->bounty>12||(s->spoils&&(s->zone!=33+s->spoils||s->beastHP||!(s->slain&(1u<<(s->spoils-1))))))return 0;
 if(s->zone>=34&&s->zone<40&&s->beastHP>(int[]){26,38,54,70,91,120}[s->zone-34])return 0;
 if(s->solved&~(s->glyphs&s->bones&s->slain))return 0;
 if(s->finished&&s->solved!=63)return 0;
 if(s->lore&~0x1fffu)return 0;
 each(i,s->favour)if(s->favour[i]>3)return 0;
 each(i,s->feed)if((unsigned)s->feed[i]>9)return 0;
 each(i,s->petName){
  const char *a=s->petName[i];if(a[15])return 0;
  for(;*a;a++)if(!validPetLetter(*a))return 0;
 }
 each(i,s->snacks)if((unsigned)s->snacks[i]>3)return 0;
 if((unsigned)s->pattern>=27||(s->owned&~((1u<<STAFF)-16u))||(s->runes&~s->owned))return 0;
 each(i,s->fit)if(s->fit[i]&&((unsigned)s->fit[i]>=STAFF||stock[s->fit[i]].slot!=i||!(s->owned&(1u<<s->fit[i]))))return 0;
 if((s->fit[HAND]&&(s->gear&2))||(s->fit[GUARDIAN]&&(s->gear&4)))return 0;
 if(s->tempo<48||s->tempo>180||(unsigned)s->notes>32||(unsigned)s->stowed>=16||(s->stowed&s->gear))return 0;
 for(int i=0;i<s->notes;i++)if(s->score[i]>10)return 0;
 return s->version==280&&(unsigned)s->copper<=9999&&(unsigned)s->gear<16&&(unsigned)s->zone<countof(maps)
  &&s->x>=0&&s->y>=0&&s->x<maps[s->zone].w&&s->y<maps[s->zone].h&&(unsigned)s->face<4
  &&s->maxhp>=3&&s->maxhp<=6&&s->hp>0&&s->hp<=s->maxhp&&(unsigned)s->mission<=3&&(unsigned)s->outcome<=3
  &&(unsigned)s->potion<=3&&(unsigned)s->scored<=300&&(unsigned)s->guard<=2&&(unsigned)s->judgment<=3;
}
#ifdef _WIN32
static int recordPath(wchar_t *path,int slot){
 DWORD n=GetEnvironmentVariableW(L"LOCALAPPDATA",path,500);
 if(!n||n>=500)return 0;
 wcscat(path,L"\\The Legend of Lord June");CreateDirectoryW(path,NULL);
 wcscat(path,((const wchar_t*[]){L"\\chapter1-bells28.sav",L"\\chapter1-book1.sav",L"\\chapter1-book2.sav",L"\\chapter1-book3.sav"})[slot]);
 return 1;
}
#else
// The native test harness runs with its own isolated, in-memory slots.
static Save testRecords[4];
#endif
static int storeRecord(int slot,const Save *state){
 if((unsigned)slot>=4||!validRecord(state))return 0;
#ifdef _WIN32
 wchar_t path[600],temp[610];if(!recordPath(path,slot))return 0;
 wcscpy(temp,path);wcscat(temp,L".tmp");
 FILE *f=_wfopen(temp,L"wb");if(!f)return 0;
 Save disk=*state;disk.version=6100;
 int ok=fwrite(&disk,sizeof disk,1,f)==1;
 if(fclose(f)||!ok||!MoveFileExW(temp,path,MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)){DeleteFileW(temp);return 0;}
#else
 testRecords[slot]=*state;
#endif
 return 1;
}
static int decodePrevious(Save *s,size_t bytes){
 _Static_assert(offsetof(Save,cleared)==552,"5.3 save prefix");
 _Static_assert(offsetof(Save,cargo)==580,"5.4 save prefix");
 _Static_assert(offsetof(Save,jobs)==600,"5.5 save prefix");
 if(s->version==5600){if(bytes!=604)return 0;s->version=280;return 1;}
 if(s->version==5500){
  if(bytes!=600)return 0;
  s->jobs=s->duty=s->judgements=0;s->version=280;return 1;
 }
 if(s->version==5400){
  if(bytes!=580)return 0;
  memset(s->cargo,0,sizeof *s-580);
  s->version=280;return 1;
 }
 if(bytes>552)return 0;
 memset(s->cleared,0,sizeof *s-552);
 if(s->guard==2)trainOnce(s);
 if(s->version==280&&bytes==offsetof(Save,feed)){
  memset(&s->feed,0,552-bytes);return 1;
 }
 if(s->version==2100&&bytes==offsetof(Save,lore)){
  memset(&s->lore,0,552-bytes);
 }else if(s->version==2110&&bytes==offsetof(Save,finds)){
  memset(s->finds,0,552-bytes);
 }else if(s->version==4100&&bytes==offsetof(Save,glyphs)){
  memset(&s->glyphs,0,552-bytes);
 }else if((s->version==5000||s->version==5120)&&bytes==offsetof(Save,hunted)){
  s->hunted=s->coffers=0;
  if(s->version==5120){s->version=280;return 1;}
  s->spoils=s->bounty=0;
  // Wounded guardians keep their health fraction when moving up from 5.0.
  if(s->zone>=34&&s->zone<40&&s->beastHP>0){
   int i=s->zone-34,old=(int[]){8,11,14,17,21,28}[i],hp=(int[]){26,38,54,70,91,120}[i];
   if(s->beastHP>old)return 0;
   s->beastHP=(s->beastHP*hp+old-1)/old;
  }
 }else if(s->version==5200&&bytes==552){
  if(s->hunted>>18)return 0;
  if(s->zone>=34&&s->zone<40)s->cleared[s->zone-34]=s->hunted;
 }else return 0;
 s->version=280;return 1;
}
// 1 = readable, 0 = empty, -1 = unreadable.
static int decodeRecord(Save *s,size_t bytes){
 _Static_assert(offsetof(Save,roomKey)==604,"Keep 5.6 saves readable");
 _Static_assert(offsetof(Save,huntXP)==608,"Keep 5.7 and 6.0 saves readable");
 if(s->version==6100){if(bytes!=sizeof *s)return 0;s->version=280;return 1;}
 if(bytes>608)return 0;
 memset(&s->huntXP,0,sizeof *s-608);
 if(s->version==5700){if(bytes!=608)return 0;s->version=280;return 1;}
 int previouslyPaid=s->version>=5500;
 if(!decodePrevious(s,bytes))return 0;
 // Only a resident can have saved inside an inn on the old build.
 s->roomKey=0;
 if(previouslyPaid)switch(s->zone){
 case 4:case 17:s->roomKey=4;break;
 case 22:case 26:s->roomKey=26;break;
 case 25:s->roomKey=25;break;
 case 27:case 32:s->roomKey=27;break;
 }
 if(!previouslyPaid&&!s->watch)s->watch=1;
 s->leave=!!(s->jobs||s->duty||s->mission||s->guard);
 return 1;
}
static int readRecord(int slot,Save *dest){
 if((unsigned)slot>=4)return -1;
 Save s={0};
#ifdef _WIN32
 wchar_t path[600];if(!recordPath(path,slot))return -1;
 int legacy=0;
 FILE *f=_wfopen(path,L"rb");
 while(!f&&!slot&&legacy<2&&errno==ENOENT){
  legacy++;path[wcslen(path)-5]=L'8'-legacy;f=_wfopen(path,L"rb");
 }
 if(!f)return errno==ENOENT?0:-1;
 size_t n=legacy==2?offsetof(Save,stowed):legacy?offsetof(Save,owned):sizeof s;
 size_t bytes=fread(&s,1,n,f);
 int ok=fgetc(f)==EOF&&!ferror(f)&&((legacy&&bytes==n)||(!legacy&&decodeRecord(&s,bytes)));fclose(f);
 if(!ok)return -1;
 if(legacy==2&&s.version==260){s.version=280;s.tempo=96;}
 if(legacy==1&&s.version==270)s.version=280;
#else
 s=testRecords[slot];if(!s.version)return 0;
#endif
 if(!validRecord(&s))return -1;
 *dest=s;return 1;
}
static int save(int writing){
 if(writing){if(!storeRecord(0,&g))return 0;hasSave=1;}
 else hasSave=readRecord(0,&g)==1;
 return hasSave;
}
