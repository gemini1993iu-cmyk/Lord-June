// The water, banks, bridge and mooring timbers are from LPC forest_tiles.
// Register the floor, collision and occlusion at the same world coordinates.
static void floorSpace(int z,int w,int h){
 maps[z]=(Img){w,h,calloc(w*h,4)};
 depth[z]=(Img){w,h,calloc(w*h,4)};
 masks[z]=(Img){w,h,calloc(w*h,4)};
 if(!maps[z].p||!depth[z].p||!masks[z].p)abort();
}
static int bankEdge(int y){
 return 489+(int)(18*sinf(y*.03f)+10*sinf(y*.063f)+8*sinf(y*.14f));
}
static void buildReach(void){
 Img wood=load("reach.png");
 floorSpace(REACH,1408,512);
 for(int y=0;y<512;y++)for(int x=0;x<1408;x++){
  int p=y*1408+x,west=x<704,u=west?x:1407-x;
  int edge=bankEdge(west?y:511-y),k=edge-u;
  int v=y+(int)(9*sinf(x*.014f));
  v=clamp(v,0,511);
  int ix=v*1408+(west?x+532:1407-u);
  U c=maps[1].p[ix];
  int stone=v<229||v>361,base=0;
  if(west&&x<122)c=maps[1].p[v*1408+x+944];
  if(k<78){
   U grass=wood.p[(y%32)*wood.w+x%32];
   c=mix(c,tint(grass,.94,.90,1.22),clamp((78-k)*5,0,235));
  }
  // A broad current with a shallow shelf along each bank.
  if(k<0){
   int tx=167+((x+y/48*13)%19),ty=341+(y%20);
   c=wood.p[ty*wood.w+tx];
   float shelf=.62f+.26f*cosf((y+x*.24f)*.026f)+.26f*expf(k*.034f);
   c=tint(c,shelf,shelf,lo(1,shelf+.15f));
   stone=1;
  }
  if(abs(k)<10){
   U r=wood.p[(138+k)*wood.w+(y%96)];
   if((r>>24)>70)c=tint(r,.9,.86,.9);
  }
  if(x>=448&&x<960&&y>=242&&y<366){
   int j=(y-242)*32/124;
   c=wood.p[(192+j)*wood.w+192+(x-448)%128];
   if(j<2||j>29)c=tint(c,.65,.55,.63);
   stone=y<249||y>360;
  }
  // Quay house. Use the full gabled facade and its doorstep, with a
  // flattened stone apron so no collision remains from the old roadside.
  if(x>=116&&x<368&&y<=269){
   int sx=570+x-241,sy=clamp(y+9,0,280);
   int d=lo(lo(x-116,367-x),269-y);
   U h=maps[2].p[1216*sy+sx];
   c=mix(c,tint(h,.9,.85,1.01),clamp(11*d,0,256));
   stone=y<235;
  }
  if(x>=166&&x<315&&y>=234&&y<260)stone=0;
  float t=.52f+.28f*expf(-sq((y-294)/127.f));
  maps[REACH].p[p]=0xff000000|tint(c,t*.72,t*.92,t*1.17);
  depth[REACH].p[p]=base;
  masks[REACH].p[p]=stone?255:(x>=448&&x<960?1:3);
 }
 // Uprights cast short shadows and obscure the feet on the near side.
 for(int i=0;i<7;i++)for(int side=0;side<2;side++){
  int px=470+78*i,py=side?372:249;
  for(int j=0;j<42;j++)for(int l=0;l<14;l++){
   int p=(py-41+j)*1408+px-7+l;
   U c=wood.p[(j*3/2)*wood.w+453+l];
   if((c>>24)>64){
    maps[REACH].p[p]=0xff000000|tint(c,.63,.63,.79);
    depth[REACH].p[p]=py;
   }
  }
 }
 free(wood.p);
 // Customs desk. The drawers, ledger and strongbox face the quay entrance.
 floorSpace(HALL,640,448);
 for(int y=0;y<448;y++)for(int x=0;x<640;x++){
  int p=y*640+x;
  U c=maps[14].p[p];
  // Refit the apothecary shell as a weighing house. Patch only the
  // tabletop and the wall directly behind the glassware.
  if(x>223&&x<414&&y>=154&&y<194){
   if(y<174)c=maps[14].p[y*640+204+x%13];
   else c=maps[14].p[y*640+268+x%14];
  }
  float t=.5+.38f*expf(-sq((x-327)/258.f)-sq((y-192)/211.f));
  maps[HALL].p[p]=0xff000000|tint(c,1.12*t,.86*t,.91*t);
  masks[HALL].p[p]=x<39||x>601||y<160||(y>407&&(x<265||x>375))||y>430||
   (y<224&&x>201&&x<405)||(x<195&&y<354)||(x>452&&y<358)?255:1;
 }
}
