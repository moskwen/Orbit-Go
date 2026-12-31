// Original, low-cost fallback art for systems without a cover.
static void systemArt(int accent,int id,int offset){
 int x=444+offset,y=136,w=315,h=207;
 int ink=blend(bg,0x05080e,.55f),edge=blend(bg,accent,.22f);
 box(x,y,w,h,ink);
 for(int j=0;j<16;j++)box(x,y+j*13,w,1,blend(ink,accent,.08f));
 for(int j=0;j<15;j++)box(x+j*22,y,1,h,blend(ink,accent,.07f));
 box(x,y,w,2,edge);box(x,y+h-2,w,2,edge);
 int kind=id%3;
 if(kind==0){
  // Handheld silhouette and controls.
  box(x+108,y+29,98,151,edge);box(x+111,y+26,92,151,blend(ink,accent,.34f));
  box(x+118,y+37,78,73,ink);box(x+124,y+43,66,59,blend(ink,accent,.16f));
  box(x+130,y+84,15,2,accent);box(x+138,y+76,20,2,accent);box(x+155,y+67,15,2,accent);
  box(x+123,y+130,21,6,ink);box(x+130,y+123,6,20,ink);
  box(x+171,y+124,8,8,ink);box(x+182,y+117,8,8,ink);
  for(int j=0;j<4;j++)box(x+166,y+151+j*4,21,1,ink);
 }else if(kind==1){
  // Cartridge silhouette.
  box(x+90,y+43,136,124,edge);box(x+94,y+38,128,123,blend(ink,accent,.30f));
  box(x+103,y+48,110,73,ink);box(x+109,y+54,98,61,blend(ink,accent,.15f));
  for(int j=0;j<7;j++)box(x+112+j*13,y+135,5,22,ink);
  box(x+120,y+83,69,2,accent);box(x+120,y+91,43,2,edge);
 }else{
  // Desktop console and gamepad.
  box(x+48,y+70,219,65,edge);box(x+52,y+65,211,64,blend(ink,accent,.31f));
  box(x+68,y+78,104,7,ink);box(x+184,y+77,58,3,edge);
  box(x+101,y+137,113,32,edge);box(x+106,y+133,103,30,blend(ink,accent,.26f));
  box(x+116,y+145,19,5,ink);box(x+123,y+139,5,17,ink);
  box(x+186,y+141,7,7,ink);box(x+196,y+148,7,7,ink);
 }
 label(x+9,y+12,145,0,muted,"ARQUIVO LOCAL");
 label(x+185,y+194,120,0,muted,"ORBIT / LIBRARY");
}
