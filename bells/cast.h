// Fixed roles and wanderers share one registry. Only column zero is an
// idle pose. Column one is a step, never an alternative standing frame.
#include "company.h"
enum {FIRST_SHOP=27, GUILD_CLERK=45, FIRST_WALKER=46};
static Img folk[countof(likeness)];
static void dressCourt(void){
 each(i,folk)if(likeness[i]||i==GUILD_CLERK){
  char file[32];sprintf(file,"person%d.png",i);
  folk[i]=load(file);
  if(folk[i].w!=(i<FIRST_WALKER?64:576)||folk[i].h!=256)exit(7);
 }
}
