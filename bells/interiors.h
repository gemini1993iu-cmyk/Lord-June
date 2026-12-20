// Reassemble the bed and fireplace from the LPC tiles in the room atlases.
// The original four maps never pass through this function.
static void tileRegion(Img dst,int x,int y,int w,int h,Img atlas,int u,int v,int sw,int sh){
 for(int j=0;j<h;j++)for(int i=0;i<w;i++)
  dst.p[(y+j)*dst.w+x+i]=atlas.p[(v+j*sh/h)*atlas.w+u+i*sw/w];
}
static void furnishings(void){
 Img room4=maps[4];
 static U saved[640*416];memcpy(saved,room4.p,sizeof saved);
 Img source={640,416,saved};
 // Two pillows, one coverlet, one walnut footboard.
 tileRegion(room4,73,126,141,135,source,203,130,11,135);
 tileRegion(room4,78,133,128,35,source,79,134,68,21);
 tileRegion(room4,78,164,128,95,source,78,188,66,71);
 for(int i=0;i<2;i++){
  Img hall=maps[i?8:4];int x=i?279:283,y=i?100:88;
  // A single fire under a lintel. Replace other animation frames with wall masonry.
  for(int j=0;j<3;j++)tileRegion(hall,x+j*25,0,25,y,source,154,0,25,y);
  tileRegion(hall,x,y,75,9,source,284,37,72,9);
 }
}
