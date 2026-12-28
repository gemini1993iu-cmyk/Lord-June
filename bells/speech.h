// Speech is rendered on top of a live view of the world, with independent speakers.
static void bubbleRound(int x,int y,int w,int h,int rad,U c,int a){
 for(int j=0;j<h;j++){
 int d=hi(0,rad-lo(j,h-j-1)),off=rad-sqrtf(rad*rad-d*d);
 box(x+off,y+j,w-2*off,1,c,a);}
}
// Camera positions are independent of the walking sprites. The middle ground
// uses an eye-level portrait. The near edge is the other side of the exchange.
static int speechTop=648;
static int locationView(){
 switch(g.zone){
 case 4:case 17:case 22:case 25:case 26:case 27:return 0;
 case 0:case 5:case 6:case 12:case 24:return 2;
 case 7:return 3;
 case 8:case 9:case 15:case 20:return 4;
 case 1:case 2:return 5;
 case 10:case 11:return 7;
 case 13:return 1;
 case 3:return 8;
 default:return 6;
 }
}
static int actorFace(int id){
 if(id==104)return 41;
 if(id>=CHAMBERLAIN&&id<countof(obj))return 27+id-CHAMBERLAIN;
 return id>0&&id<27&&faces[id].p?id:0;
}
static int merchantFace(){
 return ((int[]){42,36,43,38,39,35,40,44,5,37})[storeId];
}
static void actor(int id,int mid,int top,int tall,int reverse,float light){
 Img a=faces[id];Crop p=framing[id];
 float scale=1000.f*tall/(p.extent*a.h),dx=(reverse?-1:1)/scale;
 float cy=a.h*.001f*p.y,cx=a.w*.001f*p.cx;
 for(int y=0;y<H;y++){
  float v=cy+(y-top)/scale;
  if(v<0||v>=a.h-1)continue;
  int row=(int)v*a.w,ky=(v-(int)v)*256;
  float s=light*(1.01f-.32f*smooth((y-290)/320.f));
  for(int x=0;x<W;x++){
   float u=cx+dx*(x-mid);
   if(u<0||u>=a.w-1)continue;
   int q=row+(int)u,kx=(u-(int)u)*256;
   U *c=a.p+q;
   if(!((c[0]|c[1]|c[a.w]|c[a.w+1])>>24))continue;
   int alpha=((((c[0]>>24)*(256-kx)+(c[1]>>24)*kx)*(256-ky)+((c[a.w]>>24)*(256-kx)+(c[a.w+1]>>24)*kx)*ky)>>16);
   U color=mix(mix(c[0],c[1],kx),mix(c[a.w],c[a.w+1],kx),ky);
   if(!id||id==6)color=inks(color,id,light>.86f,u,v);
   // Warm window light falls off toward the near shoulder.
   float edge=1.f-.18f*smooth((x-650)/420.f);
   U lit=tint(color,s*edge*1.08f,s*edge,s*.95f);
   U *dst=&pix[y*W+x];*dst=mix(*dst,lit,alpha+1);
  }
 }
}
static void composeShot(int npc,int reverse){
 static U still[W*H];static int last=-1;
 int z=g.zone,id=(z*64+npc)*2+reverse;
 if(last==id){memcpy(pix,still,sizeof still);return;}
 last=id;
 Img scene=scenery[locationView()];
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
  float a=(.85f-.36f*(sq((x-523)/644.f)+sq((y-254)/593.f)));
  U c=scene.p[(int)(y*scene.h/H)*scene.w+x*scene.w/W];
  pix[y*W+x]=mix(0x0b1219,tint(c,1.02,.94,.88),clamp(a*256,36,253));
 }
 if(z==13){actor(npc==28?27:28,93,134,424,0,.70f);actor(30,794,99,449,1,.60f);}
 if(z==0){actor(npc==7?3:7,108,137,430,0,.74f);actor(32,751,120,444,1,.65f);}
 if(z==11)actor(npc==22?23:22,110,150,422,0,.72f);
 if(z==12||z==5)actor(npc==30?32:30,105,141,431,0,.71f);
 if(z==8)actor(npc==19?29:19,98,153,399,0,.72f);
 if(npc&&reverse){
  actor(0,392,47,451,0,1.07f);
  actor(npc,1118,-52,843,1,.54f);
 }else if(npc){
  actor(npc,382,npc==31?142:67,493,0,1.05f);
  actor(0,1114,-42,725,1,.65f);
 }else actor(0,389,62,450,0,1.04f);
 fog(373,275,0x040508,239,0);
 fog(0,90,0x0b0b0f,98,1);
 memcpy(still,pix,sizeof still);
}
static void subtitle(int f,int x,int y,const char*s,U c){
 for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++)if(i||j)text(f,x+i,y+j,s,0x0b0705);
 text(f,x,y,s,c);
}
// Wrap before placing the choice list. The pointer uses precisely these rows.
static int spoken(int f,int x,int y,int maxWidth,int centerAlign,const char *s,int step,U color,int draw){
 int rows=0;
 while(s&&*s){
  int j=0,last=0,width=0;char b[512];
  while(j<510&&s[j]&&s[j]!='\n'){
   int c=(unsigned char)s[j]-32;if(s[j]==' ')last=j;
   if((unsigned)c<96)width+=widths[f][c];
   if(width>maxWidth&&j){if(last)j=last;break;}j++;
  }
  memcpy(b,s,j);b[j]=0;
  if(draw)subtitle(f,x-(centerAlign?len(f,b)/2:0),y+rows*step,b,color);
  s+=j;if(*s==' '||*s=='\n')s++;rows++;
 }
 return rows;
}
static void conversation(int face,const char *name,const char *line,const char **opts,int n,const char *heading){
 composeShot(face,face&&dialog<READ_RELIC&&!atCounter()&&!(dialog>=37&&dialog<=46)&&!strcmp(name,"June"));
 int f=23,step=31,w=945;
 int rows=spoken(f,0,0,w,1,line,step,0,0);
 int base=594-(rows-1)*step,top=base-36;
 int total=0,sizes[5];
 for(int i=0;i<n;i++){sizes[i]=12+28*spoken(23,0,0,455,0,opts[i],28,0,0);total+=sizes[i];}
 int first=hi(48,lo(467,top-35)-total),x=675;
 if(first<speechTop)speechTop=first;
 if(heading)subtitle(20,576-len(20,heading)/2,45,heading,0xffdc94);
 if(n){
  for(int xx=518;xx<W;xx++){
   int a=181*smooth((xx-518)/167.f);
   box(xx,first,1,total,0x0a0705,a);
   for(int j=0;j<36;j++){
    int k=a*smooth(1-j/36.f);
    dot(xx,first-j-1,mix(pix[(first-j-1)*W+xx],0x0a0705,k));
    dot(xx,first+total+j,mix(pix[(first+total+j)*W+xx],0x0a0705,k));
   }
  }
 }
 for(int i=0,y=first;i<n;i++){
  answerArea(x-52,y,W-x+40,sizes[i]);
  if(choice==i){
   int u=x-24,v=y+19;
   for(int j=-8;j<=8;j++){
    int end=9-abs(j)*2;
    rect(u-9,v+j,end+10,1,0xfdda81);
    if(abs(j)<6)rect(u-7,v+j,end+2,1,0x32210f);
   }
  }
  spoken(23,x,y+19,455,0,opts[i],28,i==choice?0xffd56d:0xfffbee,1);
  y+=sizes[i];
 }
 subtitle(20,576-len(20,name)/2,top+1,name,0xffd797);
 spoken(f,576,base,w,1,line,step,0xfffdf4,1);
 if(!n)subtitle(20,1008,625,"E   Continue",0xe3c79b);
}
static void speech(){
 Speech s=lines(dialog);
 int cast=human(speaker)?speaker:human(s.who)?s.who:0;
 const char *who=s.who==0?"June":cast>=CHAMBERLAIN?obj[cast].label:cast?names[cast]:"June";
 if(dialog==818||dialog==819){
  composeShot(18,dialog==819);
  title(21,576,401,dialog==818?"Sister Linnet":"June",GOLD);
  title(23,576,449,dialog==818?s.s:"Play the prayer with the arrow keys or WASD.",CREAM);
  for(int i=0;i<4;i++){
   int x=408+i*112;
   diamond(x,501,melody>i?10:6,melody>i?MINT:GOLD);
   title(23,x,540,((char*[]){"D","F#","A","E"})[i],CREAM);
   title(20,x,575,((char*[]){"Up","Left","Right","Down"})[i],SILVER);
  }
  return;
 }
 char rank[152];const char *tag=NULL;
 if(dialog>=OFFER_WORK&&dialog!=FREE_TALK){
  if(dialog==CHECK_SEAL||g.jobs==15)sprintf(rank,"Royal favour    %d / 15",g.jobs);
  else if(dialog==REPORT_WORK)sprintf(rank,"Warrant %d    /    %s        +%d copper",g.jobs+1,warrants[g.jobs].title,3+g.jobs/5+(g.judgements>>g.jobs&1));
  else sprintf(rank,"Warrant %d    /    %s        Favour %d / 15",g.jobs+1,warrants[g.jobs].title,g.jobs);
  tag=rank;
 }
 const char *options[]={s.a,s.b,s.c};
 conversation(actorFace(cast),who,s.s,options,s.a?2+!!s.c:0,tag);
}

static void feedConversation(){
 char b[3][84];const char *o[]={b[0],b[1],b[2],"Leave"};
 for(int i=0;i<3;i++)snprintf(b[i],sizeof b[i],"%s   -   1 copper   (own %d)",item(APPLE+i).name,g.feed[i]);
 const char *uses[]={"For horses, cattle, sheep and pigs","For cats and hounds","For hens and wild birds",""};
 conversation(g.zone==13?36:g.zone==10?38:40,"Feed merchant",answer,o,4,uses[choice]);
 wallet(46,51,78,24);
}
