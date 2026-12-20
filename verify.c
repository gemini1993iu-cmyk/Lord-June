#include "main.c"
int main(){
 init();
 int mx=0;
 for(int j=0;j<5;j++){
 g.mission=j%4;g.witness=j==4;g.tracks=j==3;g.bell=j%3;g.shrine=j%2;g.herb=j%2;g.thanks=j==3;
 for(int n=0;n<=611;n++){
  Speech m=lines(n);
  int rows=wrap(1,0,0,m.s,660,33,0,0);int num=m.c?3:m.b?2:m.a?1:0;
  int h=hi(195,(num?78:93)+33*rows+31*num);
  if(h>mx)mx=h;
  if(h>310||(m.a&&(len(0,m.a)>627||(m.b&&len(0,m.b)>627)||(m.c&&len(0,m.c)>627))))printf("issue %d h%d\n",n,h);
 }
 }
 printf("max panel %d\n",mx);for(int j=0;j<3;j++){
  g.zone=j;g.bell=0;g.mission=1;g.cut=1;int w=maps[j].w,h=maps[j].h;byte*visited=calloc(1,w*h);int *q=malloc(sizeof(int)*w*h);int read=0,num=0;
  q[num++]=(int[]){198*w+270,208*w+48,300*w+43}[j];visited[q[0]]=1;
  int close[17]={0};
  while(read<num){
  int p=q[read++],x=p%w,y=p/w;g.x=x;g.y=y;int id=nearest();close[id]++;
  for(int i=0;i<4;i++){int d=(int[]){p+1,p-1,p+w,p-w}[i];if(!visited[d]&&!solid(d%w,d/w)){q[num++]=d;visited[d]=1;}}
  }
  if(j==2){ for(int y=318;y<486;y+=5){fprintf(stderr,"%d",y);for(int x=480;x<=780;x+=5)fprintf(stderr,"%c",visited[y*w+x]?32:solid(x,y)?35:46);fprintf(stderr,"\n");}}each(i,obj)if(obj[i].z==j)printf("%s reach %s\n",obj[i].tag,close[obj[i].id]?"ok":"FAIL");
 }
}
