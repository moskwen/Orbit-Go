// Developer tool. Render a fixed, portable alpha atlas using SDL2_ttf.
#include <SDL.h>
#include <stdio.h>
#include <dlfcn.h>
#include <stdint.h>
int main(int argc,char**argv){
 void*h=dlopen("SDL2.framework/SDL2",RTLD_NOW|RTLD_GLOBAL);
 void*t=dlopen("SDL2_ttf.framework/SDL2_ttf",RTLD_NOW);
 if(!h||!t)return 1;
 int(*init)(void)=dlsym(t,"TTF_Init");
 void*(*openfont)(const char*,int)=dlsym(t,"TTF_OpenFont");
 SDL_Surface*(*glyph)(void*,Uint16,SDL_Color)=dlsym(t,"TTF_RenderGlyph_Blended");
 void(*drop)(SDL_Surface*)=dlsym(h,"SDL_FreeSurface");
 if(init())return 2;
 int sizes[]={17,23,29,19,27,32,21,31,34},special[]={8592,8594,8230,8217};
 FILE*f=fopen(argc==3?argv[2]:"orbit.atlas","wb");if(!f)return 3;
 for(int i=0;i<(argc==3?9:3);i++){
  void*font=openfont(argc==3?argv[1]:"SpaceGrotesk.ttf",sizes[argc==3?i:i+3]);if(!font)return 4;
  for(int n=32;n<260;n++){
   int c=n<256?n:special[n-256];if(c>=127&&c<160)c='?';
   SDL_Surface*s=glyph(font,c,(SDL_Color){255,255,255,255});
   if(!s)s=glyph(font,'?',(SDL_Color){255,255,255,255});
   unsigned char a[2306]={0};a[0]=s->w>48?48:s->w;a[1]=s->h>48?48:s->h;
   for(int y=0;y<a[1];y++)for(int x=0;x<a[0];x++){
    uint32_t px=((uint32_t*)((char*)s->pixels+y*s->pitch))[x];
    a[2+y*48+x]=(px&s->format->Amask)>>s->format->Ashift;
   }
   if(argc==3){
    fwrite(a,1,2,f);
    for(int y=0;y<a[1];y++){
     unsigned char l=0,b=a[0];unsigned char*row=a+2+y*48;
     while(l<b&&!row[l])l++;
     while(b>l&&!row[b-1])b--;
     fputc(l,f);fputc(b-l,f);fwrite(row+l,1,b-l,f);
    }
   }else fwrite(a,1,sizeof a,f);
   drop(s);
  }
 }
 return fclose(f);
}
