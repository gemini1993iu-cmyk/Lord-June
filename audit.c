#include "main.c"
int main(){
init();for(int j=0;j<4;j++){g.bell=j;g.mission=j;g.herb=j;g.witness=j;g.tracks=j;for(int n=0;n<=611;n++){Speech l=lines(n);if(len(1,l.s)>1700)printf("%d text %d\n",n,len(1,l.s));if(l.a&&len(0,l.a)>620)puts(l.a);}}
for(int i=1;i<=5;i++)printf("%d story %d,%d\n",i,len(2,story[i][0]),len(2,story[i][1]));
each(i,obj){NPC p=obj[i];printf("%s %d: %d\n",p.tag,p.id,masks[p.z].p[p.x+p.y*masks[p.z].w]&255);}
}
