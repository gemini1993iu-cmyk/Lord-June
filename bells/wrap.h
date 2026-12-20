static int wrap(int f,int x,int y,const char*s,int w,int h,U c,int show){
 int n=0;
 while(*s){
 char b[512];int last=0,j=0,l=0;
 while(s[j]&&s[j]!='\n'&&j<510){
 l+=widths[f][s[j]-32];
 if(s[j]==' ')last=j;
 if(l>w&&last){j=last;break;}j++;}
 memcpy(b,s,j);b[j]=0;if(show)text(f,x,y,b,c);s+=j;
 if(*s==' '||*s=='\n')s++;
 y+=h;n++;}
 return n;
}
