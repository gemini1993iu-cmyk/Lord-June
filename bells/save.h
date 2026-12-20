static void save(int writing){
#ifdef _WIN32
 wchar_t path[600],temp[610];
 DWORD n=GetEnvironmentVariableW(L"LOCALAPPDATA",path,500);
 if(!n||n>=500)return;
 wcscat(path,L"\\The Legend of Lord June");CreateDirectoryW(path,NULL);
 wcscat(path,L"\\chapter1-bells26.sav");wcscpy(temp,path);wcscat(temp,L".tmp");
 if(writing){
 FILE*f=_wfopen(temp,L"wb");if(!f)return;
 int ok=fwrite(&g,sizeof g,1,f)==1;if(fclose(f)||!ok)return;
 if(MoveFileExW(temp,path,MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))hasSave=1;
 }else{
 FILE*f=_wfopen(path,L"rb");if(!f)return;
 Save s={0};int ok=fread(&s,sizeof s,1,f)==1;fclose(f);
 if(ok&&s.version==260&&(unsigned)s.gold<=9999&&(unsigned)s.gear<16&&(unsigned)s.zone<14&&s.x>=0&&s.y>=0&&s.x<maps[s.zone].w&&s.y<maps[s.zone].h&&(unsigned)s.face<4&&s.maxhp>=3&&s.maxhp<=6&&s.hp>0&&s.hp<=s.maxhp&&s.mission>=0&&s.mission<=3&&s.outcome>=0&&s.outcome<=3&&s.potion>=0&&s.potion<=3&&s.scored>=0&&s.scored<=300){
 g=s;hasSave=1;}}
#else
 if(writing)hasSave=1;
#endif
}
