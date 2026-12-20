static void save(int writing){
#ifdef _WIN32
 wchar_t path[600],temp[610];
 DWORD n=GetEnvironmentVariableW(L"LOCALAPPDATA",path,500);
 if(!n||n>=500)return;
 wcscat(path,L"\\The Legend of Lord June");CreateDirectoryW(path,NULL);
 wcscat(path,L"\\chapter1-bells28.sav");wcscpy(temp,path);wcscat(temp,L".tmp");
 if(writing){
 FILE*f=_wfopen(temp,L"wb");if(!f)return;
 int ok=fwrite(&g,sizeof g,1,f)==1;if(fclose(f)||!ok)return;
 if(MoveFileExW(temp,path,MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))hasSave=1;
 }else{
 FILE*f=_wfopen(path,L"rb");int legacy=!f;
 if(!f){path[wcslen(path)-5]=L'7';f=_wfopen(path,L"rb");legacy=f?1:2;}
 if(legacy==2){path[wcslen(path)-5]=L'6';f=_wfopen(path,L"rb");if(!f)return;}
 Save s={0};int ok=fread(&s,legacy==2?offsetof(Save,stowed):legacy?offsetof(Save,owned):sizeof s,1,f)==1;fclose(f);
 if(legacy==2&&s.version==260){s.version=280;s.tempo=96;}
 if(legacy==1&&s.version==270)s.version=280;
 each(i,s.snacks)if((unsigned)s.snacks[i]>3)return;
 if((unsigned)s.pattern>=27||(s.owned&~((1u<<STAFF)-16u))||(s.runes&~s.owned))return;
 each(i,s.fit)if(s.fit[i]&&((unsigned)s.fit[i]>=STAFF||stock[s.fit[i]].slot!=i||!(s.owned&(1u<<s.fit[i]))))return;
 if(s.tempo<48||s.tempo>180||(unsigned)s.notes>32||(unsigned)s.stowed>=16||(s.stowed&s.gear))return;
 for(int i=0;i<s.notes;i++)if(s.score[i]>10)return;
 if(ok&&s.version==280&&(unsigned)s.gold<=9999&&(unsigned)s.gear<16&&(unsigned)s.zone<countof(maps)&&s.x>=0&&s.y>=0&&s.x<maps[s.zone].w&&s.y<maps[s.zone].h&&(unsigned)s.face<4&&s.maxhp>=3&&s.maxhp<=6&&s.hp>0&&s.hp<=s.maxhp&&s.mission>=0&&s.mission<=3&&s.outcome>=0&&s.outcome<=3&&s.potion>=0&&s.potion<=3&&s.scored>=0&&s.scored<=300){
 g=s;hasSave=1;}}
#else
 if(writing)hasSave=1;
#endif
}
