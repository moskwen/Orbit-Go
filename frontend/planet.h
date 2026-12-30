// A single theme-coloured texture, computed once on first use or theme change.
#include <math.h>
static int blend(int c,int d,float v){
 v=v<0?0:v>1?1:v;
 int z=0;
 for(int shift=0;shift<24;shift+=8){
  int m=(c>>shift)&255,n=(d>>shift)&255;
  z|=((int)(m+(n-m)*v))<<shift;
 }
 return z;
}
static void planet(int a){
 static SDL_Texture*art;
 static int last=-1;
 if(last!=a){
  if(art)sDestroyTexture(art);
  last=a;
  uint32_t *pixels=calloc(290*208,4);
  if(!pixels)return;
  for(int j=0;j<208;j++)for(int i=0;i<290;i++){
   float x=i-145,y=j-105,u=.944f*x-.33f*y,v=.33f*x+.944f*y;
   float q=sqrtf(u*u+v*v),ring=sqrtf(u*u+v*v*15.0f);
   int col=blend(0x121e32,0x243253,j/208.f);
   col=blend(col,a,.16f*expf(-fabsf(q-66)/23));
   if(q<=65){
    float z=sqrtf(65*65-q*q),t=v+.082f*z;
    float light=(-.62f*x-.54f*y+.49f*z)/65;
    float bands=.04f*sinf(t*.7f)+.025f*sinf(t*2.1f)+.06f*sinf(t*.19f);
    col=blend(0x152044,a,.24f+.64f*light+bands);
    if(t>-18&&t<-12)col=blend(col,0xb1e6fa,.17f);
    if(t>15&&t<25)col=blend(col,0x0b122b,.25f);
    col=blend(col,white,(light-.74f)*1.6f);
    col=blend(col,a,.56f*powf(q/65,14));
    if(v>0&&v<7)col=blend(col,bg,.36f);
   }
   if((v>=0||q>65)&&ring>85&&ring<142){
    float w=.38f+.16f*sinf(ring*.5f)+.13f*sinf(ring*2.35f);
    if(ring>107&&ring<111)w=.04f;
    if(ring>126&&ring<137)w*=.25f;
    if(ring<88||fabsf(ring-115)<1||fabsf(ring-139)<1)w=.95f;
    col=blend(col,blend(a,white,.62f),w*(v<0?.64f:1));
   }
   if(skin==3){
    float depth=j-112,dist=sqrtf(x*x+(j-66)*(j-66));
    col=blend(bg,a,.32f*expf(-fabsf(depth)/14.f));
    if(depth>0&&(fabsf(remainderf(x*55/(depth+9),26))<.8f||fabsf(remainderf(2100/(depth+9),14))<.65f))col=blend(col,a,.65f);
    if(j==112)col=a;
    float edge=fabsf(dist-38);
    col=blend(col,a,.64f*expf(-edge/5.f));
    if(edge<1.8f)col=white;
    if(fabsf(dist-29)<1.2f)col=0xff962b;
   }
   pixels[j*290+i]=0xff000000u|col;
  }
  SDL_Surface*surface=sCreateRGBSurfaceFrom(pixels,290,208,32,1160,0xff0000,0xff00,255,0xff000000);
  art=surface?sCreateTextureFromSurface(r,surface):NULL;
  if(surface)sFreeSurface(surface);free(pixels);
 }
 SDL_Rect dst={626+artOffset,195,290,208};
 if(art)sRenderCopy(r,art,NULL,&dst);
 for(int j=0;j<62;j++){
  int x=(j*131+frame/(1+j%4))%282-141,y=(j*j*59+19*j)%196-98;
  if(x*x+y*y<5300)continue;
  SDL_Rect s={771+artOffset+x,299+y,1+j%2,1+j%2};
  sSetRenderDrawColor(r,132+j%120,168+j%80,209+j%42,255);sRenderFillRect(r,&s);
  if(j%13==1){s.x-=2;s.w=6;sRenderFillRect(r,&s);s.x+=2;s.y-=2;s.w=2;s.h=6;sRenderFillRect(r,&s);}
 }
}
