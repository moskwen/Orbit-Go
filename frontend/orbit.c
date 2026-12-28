#define SDL_MAIN_HANDLED
#include <SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <dlfcn.h>
#include <unistd.h>
#define API(X) X(Init) X(CreateWindow) X(CreateRenderer) X(RenderSetLogicalSize) X(SetRenderDrawColor) X(RenderFillRect) X(RenderClear) X(RenderPresent) X(CreateTextureFromSurface) X(RenderCopy) X(FreeSurface) X(DestroyTexture) X(WaitEvent) X(NumJoysticks) X(JoystickOpen) X(Quit) X(GetError) X(RenderReadPixels) X(ShowCursor)
#define DECL(n) static __typeof__(&SDL_##n) s##n;
API(DECL)
static int (*ttInit)(void);
static void *(*font)(const char*,int);
static SDL_Surface*(*render)(void*,const char*,SDL_Color);
static SDL_Renderer *r;
static void *fonts[4];
static const int W=800,H=468;
static int skin,tab,sys=-1,pos,top,count,total,systems,nfav,nrecent;
static const int white=0xf5f7fa,muted=0xa8b8c7,bg=0x101624,panel=0x192336;
static int accents[]={0x69efd0,0xffae73,0xc0a5ff};
static char *themes[]={"Menta","Solar","Violeta"};
#define MAX 50000
typedef struct {char *path,*name;int system,fav;} Game;
static Game games[MAX];
static char *names[256];
static int sizes[256],rows[MAX],recent[30];
static char *tabs[]={"Consoles","Favoritos","Recentes","Ajustes"};
static char *options[]={"Abrir RetroArch","Tema","Sair para o Atari"};
static int slots[131072];
static unsigned slot(const char*p){
 unsigned x=5381;for(const unsigned char*s=(const unsigned char*)p;*s;s++)x=x*33+*s;
 x&=131071;while(slots[x]&&strcmp(games[slots[x]-1].path,p))x=(x+1)&131071;
 return x;
}
static int readid(char *p){
 return slots[slot(p)]-1;
}
static int load(void){
 FILE*f=fopen("index.tsv","r"); if(!f)return 1;
 char line[4096];size_t used=0;
 while(total<MAX && fgets(line,sizeof line,f)){
  line[strcspn(line,"\r\n")]=0;
  char *p=strchr(line,'\t');if(!p)continue;*p++=0;
  char *n=strchr(p,'\t');if(!n||!line[0])continue;*n++=0;
  if(!*p||!*n||*p=='/'||strstr(p,"../")||!strchr(p,'/'))continue;
  used+=strlen(p)+strlen(n)+2;if(used>12*1024*1024)return 1;
  if(!systems||strcmp(names[systems-1],line)){
   if(systems>=256)return 1;
   names[systems++]=strdup(line);
  }
  games[total++]=(Game){strdup(p),strdup(n),systems-1,0}; sizes[systems-1]++;slots[slot(p)]=total;
 }
 fclose(f);
 for(int j=0;j<2;j++){
  f=fopen(j?"recent.txt":"favorites.txt","r");if(!f)continue;
  while(fgets(line,sizeof line,f)){
   line[strcspn(line,"\r\n")]=0;int i=readid(line);if(i<0)continue;
   if(j){if(nrecent<30)recent[nrecent++]=i;}
   else if(!games[i].fav){games[i].fav=1;nfav++;}
  }fclose(f);
 }
 f=fopen("state","r");if(f){
  if(fscanf(f,"%d%d%d%d",&skin,&tab,&sys,&pos)!=4){skin=tab=pos=0;sys=-1;}fclose(f);
  if(skin<0||skin>2)skin=0;
  if(tab<0||tab>3)tab=0;
  if(tab||sys<0||sys>=systems)sys=-1;
  if(pos<0||pos>MAX)pos=0;
 }return 0;
}
static int save(int kind){
 const char*path=kind==0?"favorites.txt":kind==1?"recent.txt":"state";
 FILE*f=fopen("orbit.tmp","w");if(!f)return 0;
 if(kind==0){for(int i=0;i<total;i++)if(games[i].fav)fprintf(f,"%s\n",games[i].path);}
 else if(kind==1){for(int i=0;i<nrecent;i++)fprintf(f,"%s\n",games[recent[i]].path);}
 else fprintf(f,"%d %d %d %d\n",skin,tab,sys,pos);
 int bad=ferror(f);if(fclose(f)||bad)return 0;return rename("orbit.tmp",path)==0;
}
static int list(void){return tab==1||tab==2||sys>=0;}
static void rebuild(void){
 count=0;
 if(tab==3)count=3;
 else if(tab==2){count=nrecent;memcpy(rows,recent,count*sizeof(int));}
 else if(tab==0&&sys<0)count=systems;
 else for(int i=0;i<total;i++)if(tab?games[i].fav:games[i].system==sys)rows[count++]=i;
 if(pos>=count)pos=count?count-1:0;
 if(pos<top)top=pos;
 if(pos>=top+6)top=pos-5;
}
static void box(int x,int y,int w,int h,int c){
 SDL_Rect q={x,y,w,h};sSetRenderDrawColor(r,c>>16,c>>8,c,255);sRenderFillRect(r,&q);
}
static void label(int x,int y,int max,int size,int c,const char*t){
 SDL_Surface*s=render(fonts[size],t,(SDL_Color){c>>16,c>>8,c,255});if(!s)return;
 SDL_Texture*z=sCreateTextureFromSurface(r,s);
 SDL_Rect a={0,0,s->w>max?max:s->w,s->h},b={x,y-s->h/2,a.w,a.h};
 if(z){sRenderCopy(r,z,&a,&b);sDestroyTexture(z);}sFreeSurface(s);
}
static void draw(void){
 int a=accents[skin];char b[100];
 sSetRenderDrawColor(r,16,22,36,255);sRenderClear(r);
 label(28,33,220,2,white,"ORBIT");label(111,33,60,2,a,"GO");
 label(640,33,140,0,muted,"ORBIT   /   0.2");
 box(26,62,748,1,0x334054);
 for(int i=0;i<4;i++){int x=30+i*191;label(x,90,170,1,i==tab?a:muted,tabs[i]);if(i==tab)box(x,109,83,3,a);}
 box(26,129,229,280,panel);
 // Planet and rings, rasterised only when the screen changes.
 for(int i=0;i<41;i++)box(36+(i*71)%205,139+(i*i*13)%127,i%4?2:3,2,0x546782);
 for(int pass=0;pass<3;pass++)for(int y=-65;y<=65;y++){
  int start=-98,last=0;
  for(int x=-98;x<=99;x++){
  int color=0;
  int h=4*y+x,k=x*x+h*h;
  if(pass==1){if(x*x+y*y<46*46)color=x-y>24?0x354961:a;}
  else if(k>79*79&&k<88*88&&((h<0)==(pass==0)))color=pass?white:0x7d91ac;
  if(color!=last){if(last)box(140+start,211+y,x-start,1,last);start=x;last=color;}
  }
 }
 label(43,296,195,0,a,tab==3?"PERSONALIZAR":sys>=0?"CONSOLE":"COLEÇÃO");
 label(43,329,200,2,white,tab==3?themes[skin]:sys>=0?names[sys]:tabs[tab]);
 snprintf(b,sizeof b,"%d jogos  /  %d favoritos",total,nfav);label(43,383,204,0,muted,b);
 if(!count)label(288,164,460,1,muted,tab==1?"Use X na lista para favoritar":tab==2?"Abra um jogo para começar":"Atualize o índice no Mac");
 for(int i=top;i<count&&i<top+6;i++){
  int y=129+(i-top)*47,fg=i==pos?bg:white;
  if(i==pos)box(273,y,492,43,a);
  int id=list()?rows[i]:0;
  const char*t=tab==3?options[i]:list()?games[id].name:names[i];
  label(286,y+21,357,1,fg,t);
  b[0]=0;
  if(tab==3&&i==1)snprintf(b,sizeof b,"%s",themes[skin]);
  else if(tab==0&&sys<0)snprintf(b,sizeof b,"%d",sizes[i]);
  else if(list()&&games[id].fav)snprintf(b,sizeof b,"FAV");
  if(*b)label(693,y+21,70,0,i==pos?bg:a,b);
 }
 if(count>6){box(772,129,3,278,panel);box(772,129+pos*252/(count-1),3,26,a);}
 box(26,425,748,1,0x334054);
 label(28,446,640,0,muted,list()?"A   Jogar       B   Voltar       X   Favoritar       L / R   Página":"A   Abrir       B   Voltar       ←  →   Seções");
 snprintf(b,sizeof b,"%d / %d",count?pos+1:0,count);label(667,446,124,0,a,b);
 sRenderPresent(r);
}
static int action(int k){
 if(k==30||k==31){tab=(tab+(k==30?3:1))%4;sys=-1;pos=top=0;}
 else if(k==3){
  if(sys>=0){pos=sys;sys=-1;top=0;}
  else if(tab){tab=pos=top=0;}
  else {save(2);return 1;}
 }else if(count){
  if(k==29||k==32)pos=(pos+count+(k==29?-1:1))%count;
  if(k==2||k==5){pos+=k==2?-6:6;if(pos<0)pos=0;if(pos>=count)pos=count-1;}
  if(k==0&&list()){Game*g=&games[rows[pos]];g->fav^=1;nfav+=g->fav?1:-1;if(!save(0))return 2;}
  if(k==1){
   if(tab==3){if(pos==1){skin=(skin+1)%3;save(2);}else {save(2);return pos==0?43:1;}}
   else if(sys<0&&!tab){sys=pos;pos=top=0;}
   else{
    int id=rows[pos],j=0;while(j<nrecent&&recent[j]!=id)j++;
    if(j==nrecent&&nrecent<30)nrecent++;
    if(j==30)j--;
    memmove(recent+1,recent,j*sizeof(int));recent[0]=id;
    if(tab==2)pos=0;
    if(!save(1)||!save(2))return 2;
    puts(games[id].path);return 42;
   }
  }
 }
 rebuild();return 0;
}
static void *sym(void*h,const char*n){void*p=dlsym(h,n);if(!p){fprintf(stderr,"%s\n",dlerror());exit(2);}return p;}
int main(int argc,char**argv){
 if(load())return 2;
 rebuild();
 if(argc==3&&!strcmp(argv[1],"--test")){
  for(char*p=argv[2];*p;p++){int k=*p=='a'?1:*p=='x'?0:*p=='b'?3:*p=='r'?31:*p=='l'?30:*p=='d'?32:29;int v=action(k);if(v)return v;}
  printf("%d %d %d %d\n",tab,pos,count,nfav);return 0;
 }
#ifdef __APPLE__
 void*h=dlopen("SDL2.framework/SDL2",RTLD_NOW|RTLD_GLOBAL);
 void*t=dlopen("SDL2_ttf.framework/SDL2_ttf",RTLD_NOW);
 const char*face="/System/Library/Fonts/Supplemental/Arial Bold.ttf";
#else
 void*h=dlopen("libSDL2-2.0.so.0",RTLD_NOW|RTLD_GLOBAL);
 if(!h)h=dlopen("libSDL2.so",RTLD_NOW|RTLD_GLOBAL);
 void*t=dlopen("libSDL2_ttf-2.0.so.0",RTLD_NOW);
 const char*face="/sdcard/retroarch/assets/font.ttf";
#endif
 if(!h||!t){fprintf(stderr,"SDL2/TTF unavailable: %s\n",dlerror());return 2;}
#define LINK(n) s##n=sym(h,"SDL_"#n);
 API(LINK)
 ttInit=sym(t,"TTF_Init");font=sym(t,"TTF_OpenFont");render=sym(t,"TTF_RenderUTF8_Blended");
 if(sInit(SDL_INIT_VIDEO|SDL_INIT_JOYSTICK)||ttInit())return 2;
 int preview=argc>1;
 SDL_Window*w=sCreateWindow("Orbit Go",0,0,W,H,preview?SDL_WINDOW_HIDDEN:SDL_WINDOW_FULLSCREEN_DESKTOP);
 if(!w)return 2;
 r=sCreateRenderer(w,-1,preview?SDL_RENDERER_SOFTWARE:SDL_RENDERER_ACCELERATED);
 if(!r)r=sCreateRenderer(w,-1,SDL_RENDERER_SOFTWARE);
 if(!r){fprintf(stderr,"%s\n",sGetError());return 2;}
 sRenderSetLogicalSize(r,W,H);sShowCursor(0);
 for(int j=0;j<sNumJoysticks();j++)sJoystickOpen(j);
 int sz[]={15,21,25};for(int i=0;i<3;i++)if(!(fonts[i]=font(face,sz[i])))return 2;
 draw();
 if(preview){
  unsigned char *pixels=malloc(W*H*3);if(sRenderReadPixels(r,NULL,SDL_PIXELFORMAT_RGB24,pixels,W*3))return 2;
  FILE*f=fopen(argv[1],"wb");if(!f)return 2;fprintf(f,"P6\n%d %d\n255\n",W,H);fwrite(pixels,3,W*H,f);fclose(f);return 0;
 }
 SDL_Event e;int result=0;
 while(sWaitEvent(&e)){
  int k=-1;
  if(e.type==SDL_QUIT)break;
  if(e.type==SDL_WINDOWEVENT&&e.window.event==SDL_WINDOWEVENT_EXPOSED)draw();
  if(e.type==SDL_JOYBUTTONDOWN)k=e.jbutton.button;
  if(e.type==SDL_KEYDOWN)switch(e.key.keysym.sym){
   case SDLK_RETURN:k=1;break;case SDLK_ESCAPE:k=3;break;case SDLK_x:k=0;break;
   case SDLK_UP:k=29;break;case SDLK_DOWN:k=32;break;case SDLK_LEFT:k=30;break;case SDLK_RIGHT:k=31;break;
  }
  if(k<0)continue;
  result=action(k);if(result)break;draw();
 }
 sQuit();return result==1?0:result;
}
