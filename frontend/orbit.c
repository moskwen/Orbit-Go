#define SDL_MAIN_HANDLED
#include <SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <dlfcn.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>
#include <sys/stat.h>
#define API(X) X(Init) X(CreateWindow) X(CreateRenderer) X(RenderSetLogicalSize) X(SetRenderDrawColor) X(RenderFillRect) X(RenderDrawLine) X(SetRenderDrawBlendMode) X(RenderClear) X(RenderPresent) X(CreateTextureFromSurface) X(RenderCopy) X(FreeSurface) X(DestroyTexture) X(WaitEventTimeout) X(GetTicks) X(CreateRGBSurfaceFrom) X(NumJoysticks) X(JoystickOpen) X(Quit) X(GetError) X(RenderReadPixels) X(ShowCursor)
#define DECL(n) static __typeof__(&SDL_##n) s##n;
API(DECL)
static SDL_Renderer *r;
static int strong;
static unsigned char atlas[3][228][2306];
static const int W=1024,H=600;
static int skin,tab,sys=-1,pos,top,count,total,systems,nfav,nrecent;
static const int white=0xf5f7fa,muted=0xa8b8c7;static int bg=0x101624,panel=0x192336;
static int accents[]={0x69efd0,0xffae73,0xc0a5ff,0x32eeff,0xff78aa,0x91ff94,0xffce62,0xa8dfff,0xff765c,0xeeeeee,0xb4ed65,0xf19fff,0x73ffe4,0xff546e,0xf6dc90,0x5fffd7,0xc1ff4c,0xf498ff,0x78aaff,0xffae92,0xedd2ff,0xffe668,0x33d9ff,0xff8bba,0x94ffad};
static int bases[]={0x101624,0x211514,0x1a132c,0x020a15,0x270e21,0x061c12,0x251909,0x0a1c2d,0x260f0a,0x141414,0x19210b,0x231032,0x052323,0x190916,0x221d19,0x011e22,0x0c151d,0x270932,0x070f28,0x241525,0x211943,0x251025,0x081b33,0x200c27,0x06261b};
static char *themes[]={"Menta","Solar","Violeta","TRON","Sakura","Matrix","Âmbar","Gelo","Lava","Mono","Lima","Cosmo","Oceano","Rubi","Sepia","Laguna","Acid","Disco","Cobalto","Coral","Neblina","Turbo","Radar","Bubble","Bosque"};
#define MAX 50000
typedef struct {char *path,*name;int system,fav,flags,rotate,flip,control,resume,mouse;} Game;
static Game games[MAX];
static char *names[256];
static int sizes[256],rows[MAX],recent[30];
static char *tabs[]={"Consoles","Favoritos","Recentes","Ajustes"};
static char *options[]={"RetroArch clássico","Tema","Aparência","Trackball","Spinner","Arcade Explorer","LED Studio","Scraper de jogos e capas","Motor dos jogos","RetroArch Net","Wi-Fi","Catálogo de cores","Sair para o Atari","Video Studio"};
static int diagnostic,testing,netAvailable,classic;
static char *metadata[MAX];
static pid_t scraping;
static char sample[100]="Pressione um botão ou mova um controle";
static int moving=1,ball=0,dial=0,filter=0,popup=0,choice=0,frame=0;
static char *filters[]={"Todos","Spinner","Paddle","Trackball","Vertical","Pinball"};
static char *profiles[]={"Padrão","Spinner","Paddle","Trackball","Pinball"};
static char *flips[]={"Não","L/R","←/→","B/A","R/L","→/←","A/B","←/A","A/←"};
static char *turns[]={"Normal","90°","270°"};

static char *notice="";
static unsigned key(const char*p){unsigned h=5381;for(;*p;p++)h=h*33+(unsigned char)*p;return h;}
static char *yesno(int x){return x?"Sim":"Não";}
static int slots[131072];
static unsigned slot(const char*p){
 unsigned x=5381;for(const unsigned char*s=(const unsigned char*)p;*s;s++)x=x*33+*s;
 x&=131071;while(slots[x]&&strcmp(games[slots[x]-1].path,p))x=(x+1)&131071;
 return x;
}
static int readid(char *p){
 return slots[slot(p)]-1;
}
static void loadTitles(void){
 FILE*f=fopen("titles.tsv","r");if(!f)return;
 char line[4096];
 while(fgets(line,sizeof line,f)){
  line[strcspn(line,"\r\n")]=0;
  char*n=strchr(line,'\t');if(!n)continue;*n++=0;
  int id=readid(line);if(id<0)continue;
  char*v=strchr(n,'\t');if(v)*v++=0;
  if(!*n||strlen(n)>800)continue;
  char*copy=strdup(n);if(!copy)break;
  free(games[id].name);games[id].name=copy;
  free(metadata[id]);metadata[id]=v?strdup(v):NULL;
 }
 fclose(f);
}
static int fbSystem=-1,pinSystem=-1,portsSystem=-1;
static unsigned char pinMember[MAX],portMember[MAX];
static int visible=10,percent=100,faceKey;
static void scrollList(void){
 if(pos<top)top=pos;
 if(pos>=top+visible)top=pos-visible+1;
}
static unsigned char fbMember[MAX];
#include "arcade-controls.h"
static int arcadeMask(const char *path){
 const char *slash=strchr(path,'/');if(!slash)return -1;
 size_t folder=slash-path;
 const char *groups[]={"mame","arcade","fbneo","finalburnneo","mame2003","mame2003plus","mame2000",NULL};
 int ok=0;for(int i=0;groups[i];i++)if(strlen(groups[i])==folder&&!strncasecmp(path,groups[i],folder))ok=1;
 if(!ok)return -1;
 const char *base=strrchr(slash,'/');base=base?base+1:slash+1;
 const char *dot=strrchr(base,'.');if(!dot||dot-base>=79)return -1;
 char name[80];int len=dot-base;
 for(int i=0;i<len;i++)name[i]=base[i]>='A'&&base[i]<='Z'?base[i]+32:base[i];
 name[len]=0;
 int lo=0,hi=sizeof(arcadeControls)/sizeof(arcadeControls[0]);
 while(lo<hi){int mid=(lo+hi)/2,c=strcmp(name,arcadeControls[mid].name);
  if(!c)return arcadeControls[mid].mask;
  if(c<0)hi=mid;else lo=mid+1;
 }
 return -1;
}
static void addArcade(void){
 if(systems>=256)return;
 int hasFB=!((access("../OrbitNet/cores/fbneo_libretro.so",R_OK)&&access("../../retroarch/cores/fbneo_libretro.so",R_OK)));
 int n=0,pins=0,ports=0;
 for(int i=0;i<total;i++){
  if((games[i].flags&16)||!strncasecmp(games[i].path,"Balls of Steel/",15)){pinMember[i]=1;pins++;games[i].flags|=16;}
  if(!strncasecmp(games[i].path,"Doom/",5)||!strncasecmp(games[i].path,"Wolfenstein_3D/",15)){portMember[i]=1;ports++;}
 }
 if(systems>253)return;
 int base=total;
 FILE*f=fopen("arcade.tsv","r");char line[4096];
 if(f){
  while(total<MAX&&fgets(line,sizeof line,f)){
   char*path=strchr(line,'\t');if(!path)continue;path++;
   char*name=strchr(path,'\t');if(!name)continue;*name++=0;
   name[strcspn(name,"\t\r\n")]=0;
   if(!*name||!*path||*path=='/'||strstr(path,"../")||!strchr(path,'/'))continue;
   int pin=!strncasecmp(path,"Pinball/",8),port=!strncmp(line,"Ports\t",6);
   if(!pin&&!port&&!hasFB)continue;
   int i=readid(path);
   if(i<0){i=total++;games[i]=(Game){strdup(path),strdup(name),systems};slots[slot(path)]=i+1;}
   if(pin){if(!pinMember[i]){pinMember[i]=1;pins++;games[i].flags|=16;}continue;}
   if(port){if(!portMember[i]){portMember[i]=1;ports++;}continue;}
   if(!fbMember[i]){fbMember[i]=1;n++;}
  }
  fclose(f);
 }
 if(hasFB&&!n)for(int i=0;i<total;i++){
  char*dot=strrchr(games[i].path,'.');
  if(dot&&(!strcasecmp(dot,".zip")||!strcasecmp(dot,".7z"))&&!strncasecmp(games[i].path,"mame/",5)){
   fbMember[i]=1;n++;
  }
 }
 if(pins){pinSystem=systems;names[systems]="Pinball";sizes[systems++]=pins;}
 if(ports){portsSystem=systems;names[systems]="Ports";sizes[systems++]=ports;}
 for(int i=base;i<total;i++)games[i].system=pinMember[i]?pinSystem:portMember[i]?portsSystem:systems;
 if(n){fbSystem=systems;names[systems]="FBNeo";sizes[systems++]=n;}
}
static int load(void){
 FILE*f=fopen("index.tsv","r"); if(!f)return 1;
 char line[4096];size_t used=0;
 while(total<MAX && fgets(line,sizeof line,f)){
  line[strcspn(line,"\r\n")]=0;
  char *p=strchr(line,'\t');if(!p)continue;*p++=0;
  char *n=strchr(p,'\t');if(!n||!line[0])continue;*n++=0;
  if(!*p||!*n||*p=='/'||strstr(p,"../")||!strchr(p,'/'))continue;
  char *tag=strchr(n,'\t');if(tag)*tag++=0;
  used+=strlen(p)+strlen(n)+2;if(used>12*1024*1024)return 1;
  if(!systems||strcmp(names[systems-1],line)){
   if(systems>=256)return 1;
   names[systems++]=strdup(line);
  }
  games[total++]=(Game){strdup(p),strdup(n),systems-1,0,tag?atoi(tag):0,0,0,0}; sizes[systems-1]++;slots[slot(p)]=total;
 }
 fclose(f);addArcade();
 for(int i=0;i<total;i++){
  int mask=arcadeMask(games[i].path);
  if(mask>=0)games[i].flags=(games[i].flags&~15)|mask;
 }
 for(int j=0;j<2;j++){
  f=fopen(j?"recent.txt":"favorites.txt","r");if(!f)continue;
  while(fgets(line,sizeof line,f)){
   line[strcspn(line,"\r\n")]=0;int i=readid(line);if(i<0)continue;
   if(j){if(nrecent<30)recent[nrecent++]=i;}
   else if(!games[i].fav){games[i].fav=1;nfav++;}
  }fclose(f);
 }
 f=fopen("profiles.tsv","r");if(f){
  while(fgets(line,sizeof line,f)){
   int a,b,c,v=0;if(sscanf(line,"%d %d %d%n",&a,&b,&c,&v)!=3||line[v]!='\t')continue;
   line[strcspn(line,"\r\n")]=0;int i=readid(line+v+1);
   if(i>=0&&a>=0&&a<3&&b>=0&&b<9&&c>=0&&c<5){games[i].rotate=a;games[i].flip=b;games[i].control=c;}
  }fclose(f);
 }
 f=fopen("studio.tsv","r");if(f){
  while(fgets(line,sizeof line,f)){
   int a,b,k=0;if(sscanf(line,"%d %d%n",&a,&b,&k)!=2||line[k]!='\t')continue;
   line[strcspn(line,"\r\n")]=0;int i=readid(line+k+1);
   if(i>=0&&b>=0&&b<=3){games[i].resume=a==1;games[i].mouse=b;}
  }fclose(f);
 }
 f=fopen("state","r");if(f){
  if(fscanf(f,"%d%d%d%d",&skin,&tab,&sys,&pos)!=4){skin=tab=pos=0;sys=-1;}
  if(fscanf(f,"%d%d%d%d",&moving,&ball,&dial,&filter)!=4||filter<0||filter>5)filter=0;fclose(f);
  if(skin<0||skin>24)skin=0;
  if(tab<0||tab>3)tab=0;
  if(tab||sys<0||sys>=systems)sys=-1;
  if(pos<0||pos>MAX)pos=0;
 }return 0;
}
static int save(int kind){
 const char*path=kind==0?"favorites.txt":kind==1?"recent.txt":kind==3?"profiles.tsv":kind==4?"studio.tsv":"state";
 FILE*f=fopen("orbit.tmp","w");if(!f)return 0;
 if(kind==0){for(int i=0;i<total;i++)if(games[i].fav)fprintf(f,"%s\n",games[i].path);}
 else if(kind==1){for(int i=0;i<nrecent;i++)fprintf(f,"%s\n",games[recent[i]].path);}
 else if(kind==4){for(int i=0;i<total;i++){Game g=games[i];if(g.resume||g.mouse)fprintf(f,"%d %d\t%s\n",g.resume,g.mouse,g.path);}}
 else if(kind==3){for(int i=0;i<total;i++){Game g=games[i];if(g.rotate||g.flip||g.control)fprintf(f,"%d %d %d\t%s\n",g.rotate,g.flip,g.control,g.path);}}
 else fprintf(f,"%d %d %d %d %d %d %d %d\n",skin,tab,sys,pos,moving,ball,dial,filter);
 int bad=ferror(f);if(fclose(f)||bad)return 0;return rename("orbit.tmp",path)==0;
}
static unsigned codepoint(const char**p);
#include "library.h"
#include "browse.h"
static int list(void){return searching||tab==1||tab==2||sys>=0||(!tab&&filter);}
static void rebuild(void){
 count=0;
 if(searching){for(int i=0;i<total;i++)if(matches(games[order[i]].name))rows[count++]=order[i];}
 else if(tab==3)count=netAvailable?14:11;
 else if(tab==2){count=nrecent;memcpy(rows,recent,count*sizeof(int));}
 else if(!tab&&filter){
  for(int i=0;i<total;i++){
   Game g=games[order[i]];int mask=g.flags|(g.rotate?8:0)|(g.flip?16:0);
   if(g.control)mask|=(g.control==4?16:1<<(g.control-1));
   if(mask&(1<<(filter-1)))rows[count++]=order[i];
  }
 }
 else if(tab==0&&sys<0)count=systems;
 else for(int i=0;i<total;i++)if(tab?games[order[i]].fav:sys==pinSystem?pinMember[order[i]]:sys==portsSystem?portMember[order[i]]:sys==fbSystem?fbMember[order[i]]:games[order[i]].system==sys)rows[count++]=order[i];
 if(pos>=count)pos=count?count-1:0;
 scrollList();
}
static int sx(int x){return (x*1024+400)/800;}
static int sy(int y){return (y*600+234)/468;}
static void box(int x,int y,int w,int h,int c){
 SDL_Rect q={sx(x),sy(y),sx(x+w)-sx(x),sy(y+h)-sy(y)};sSetRenderDrawColor(r,c>>16,c>>8,c,255);sRenderFillRect(r,&q);
}
static unsigned codepoint(const char**p){
 const unsigned char*s=(const unsigned char*)*p;unsigned c=*s++;
 if(c>=192){int n=c<224?1:c<240?2:3;c&=127>>(n+1);
  while(n--){if((*s&192)!=128){c='?';break;}c=c*64+(*s++&63);}
 }
 *p=(const char*)s;return c;
}
 #include "language.h"
static void label(int x,int y,int max,int size,int c,const char*t){
 t=translate(t);
 x=sx(x);y=sy(y);max=sx(max);
 typedef struct {SDL_Texture*z;char text[192];int width,size,color,face,bold;} Entry;
 static Entry cache[48];static unsigned next;
 SDL_Rect dst={x,y-24*percent/100,max,48*percent/100};
 max=max*100/percent;
 if(max>1024)max=1024;
 dst.w=max*percent/100;
 if(max<=0||!*t)return;
 for(int i=0;i<48;i++){
  Entry*e=cache+i;
  if(e->z&&e->width==max&&e->size==size&&e->color==c&&e->face==faceKey&&e->bold==strong&&!strcmp(t,e->text)){
   sRenderCopy(r,e->z,NULL,&dst);return;
  }
 }
 const char*start=t;
 static uint32_t pixels[1024*48];
 if(max>1024)max=1024;
 memset(pixels,0,max*48*sizeof(*pixels));
 int w=0;
 while(*t&&w<max){
  unsigned n=codepoint(&t);
  if(n>255)n=n==8592?256:n==8594?257:n==8230?258:n==8217?259:'?';
  if(n<32)n='?';
  if(n==256||n==257){
   int radius=6+size;
   for(int j=-radius;j<=radius;j++){
    int d=n==256?abs(j):2*radius-abs(j);
    for(int i=0;i<=2*radius&&w+i<max;i++)
     if(!j||j==1||i==d||i==d+1)pixels[(24+j)*max+w+i]=(uint32_t)c|0xff000000u;
   }
   w+=2*radius+4;continue;
  }
  unsigned char*g=atlas[size][n-32];
  int gw=g[0]>48?48:g[0],gh=g[1]>48?48:g[1];
  for(int v=0;v<gh;v++)for(int u=0;u<gw&&w+u<max;u++){
   int at=2+v*48+u;
   unsigned alpha=g[at];
   if(u)alpha+=(255-alpha)*g[at-1]/(strong?255:440);
   pixels[(v+(48-gh)/2)*max+w+u]=(uint32_t)c|(alpha<<24);
  }
  w+=gw;
 }
 if(!w)return;
 SDL_Surface*surface=sCreateRGBSurfaceFrom(pixels,max,48,32,4*max,0xff0000,0xff00,255,0xff000000);
 if(!surface)return;
 SDL_Texture*z=sCreateTextureFromSurface(r,surface);
 sFreeSurface(surface);
 if(!z)return;
 sRenderCopy(r,z,NULL,&dst);
 if(strlen(start)>=sizeof cache[0].text){sDestroyTexture(z);return;}
 Entry*e=cache+(next++%48);
 if(e->z)sDestroyTexture(e->z);
 *e=(Entry){z,"",max,size,c,faceKey,strong};strcpy(e->text,start);
}
static int coverid=-2,coverTab=-1;
static SDL_Texture*cover;
static FILE *movie;
static Uint32 due;
static int batch,videoOff,playing;
static char progress[128];
static void updateProgress(void){
 FILE*f=fopen("media.progress","r");
 if(f){if(fgets(progress,sizeof progress,f))notice=progress;fclose(f);}
}
static void playFrame(void){
 static unsigned short rgb[240*180];
 if(!movie)return;
 if(fread(rgb,sizeof rgb,1,movie)!=1){
  rewind(movie);
  if(fread(rgb,sizeof rgb,1,movie)!=1){fclose(movie);movie=NULL;return;}
 }
 SDL_Surface*v=sCreateRGBSurfaceFrom(rgb,240,180,16,480,0xf800,0x07e0,0x001f,0);
 if(v){
  SDL_Texture*t=sCreateTextureFromSurface(r,v);sFreeSurface(v);
  if(t){if(cover)sDestroyTexture(cover);cover=t;playing=1;}
 }
 due=sGetTicks()+125;
}
static int mediaPaused,artOffset;
#include "localmedia.h"
static void showcover(int id){
 if(coverid!=id||coverTab!=tab){coverTab=tab;
  if(cover)sDestroyTexture(cover);
  stopClip();playing=0;cover=NULL;coverid=id;if(movie){fclose(movie);movie=NULL;}
  if(id>=0)localArt(&games[id]);
  if(id>=0&&!cover){
   char path[64];snprintf(path,sizeof path,"covers/%08x.rgb",key(games[id].path));
   FILE*f=NULL;
   if(tab==2&&games[id].resume){
    char shot[80];snprintf(shot,sizeof shot,"sessions/%08x/preview.rgb",key(games[id].path));
    f=fopen(shot,"rb");
   }
   if(!f&&!videoOff&&!*clipName){
    char clip[64];snprintf(clip,sizeof clip,"covers/%08x.vid",key(games[id].path));
    movie=fopen(clip,"rb");due=sGetTicks()+800;
   }
   if(!f)f=fopen(path,"rb");
   if(!f&&games[id].resume&&tab!=2){
    char shot[80];snprintf(shot,sizeof shot,"sessions/%08x/preview.rgb",key(games[id].path));
    f=fopen(shot,"rb");
   }
   if(f){
    static unsigned char pixels[240*208*3];
    size_t len=fread(pixels,1,sizeof pixels,f);
    int old=len==156*144*3;
    if(old||len==sizeof pixels){
     SDL_Surface*v=sCreateRGBSurfaceFrom(pixels,old?156:240,old?144:208,24,old?468:720,255,65280,16711680,0);
     if(v){cover=sCreateTextureFromSurface(r,v);sFreeSurface(v);}
    }fclose(f);
   }
  }
 }
 if(movie&&!popup&&SDL_TICKS_PASSED(sGetTicks(),due))playFrame();
 renderArt();
}
#include "studio.h"
#include "planet.h"
#include "systemart.h"
#include "appearance.h"
#include "video.h"
static void ssRead(void);
#include "dashboard.h"
#include "wheel.h"
#include "screenscraper.h"
static void alternateList(int a){
 int layout=style[LAYOUT],id=rows[pos],textSize=style[DENSITY]==0?0:1;char line[100];
 if(layout==2){
  glass(26,129,748,280);
  int cols=2,lines=visible/2;if(lines<1)lines=1;
  int start=(pos/(lines*cols))*(lines*cols);
  for(int i=start;i<count&&i<start+lines*cols;i++){
   int x=30+(i-start)%cols*373,y=133+(i-start)/cols*(272/lines),h=272/lines;
   box(x,y,365,h-3,i==pos?a:panel);
   label(x+10,y+h/2,338,textSize,i==pos?bg:white,games[rows[i]].name);
  }
  showcover(-1);return;
 }
 if(layout==3){
  glass(26,129,748,280);showcover(-1);
  int start=top;
  for(int i=start;i<count&&i<start+visible;i++){
   int h=280/visible,y=129+(i-start)*h;
   if(i==pos)box(26,y,748,h-1,a);
   label(42,y+h/2,500,textSize,i==pos?bg:white,games[rows[i]].name);
   label(570,y+h/2,185,0,i==pos?bg:muted,names[games[rows[i]].system]);
  }
  return;
 }
 int left=layout==1,cinema=layout==4;
 glass(left?392:26,129,left?382:382,280);
 glass(left?26:429,129,left?346:346,280);
 artOffset=left?-516:0;mediaPaused=page||diagnostic;showcover(id);
 if(!cover&&!videoFrame)systemArt(a,games[id].system,left?-403:0);
 artOffset=0;
 int x=left?392:26,step=280/visible;
 for(int i=top;i<count&&i<top+visible;i++){
  int y=129+(i-top)*step;
  if(i==pos)box(x,y,382,step-1,a);
  else box(x+10,y+step-1,360,1,panel);
  label(x+14,y+step/2,350,textSize,i==pos?bg:white,games[rows[i]].name);
 }
 snprintf(line,sizeof line,"%s  /  %d",names[games[id].system],pos+1);
 label(left?40:445,390,310,1,a,line);
 if(cinema)label(445,365,310,0,muted,"SALA DE CINEMA  /  PRÉVIA");
}
static void draw(void){
 uiLang=style[LANG];int a=accents[skin];char b[100];strong=style[WEIGHT];
 visible=(int[]){11,10,9,12,8}[style[SCALE]];
 percent=(int[]){100,100,100,90,110}[style[SCALE]];
 if(list())visible=(int[]){14,10,7}[style[DENSITY]];
 faceKey=style[FACE]*5+style[SCALE];scrollList();
 bg=bases[skin];panel=blend(bg,a,.105f);sSetRenderDrawColor(r,bg>>16,bg>>8,bg,255);sRenderClear(r);backdrop(a);
 for(int i=0;i<3;i++){box(30+i*7,25-i*3,4,16+i*3,i==0?a:i==1?0x88abbc:white);}
 label(60,33,93,2,white,"ORBIT");label(155,33,60,2,a,"GO");
 const char *systemCounts[]={"%d SISTEMAS     /     %d JOGOS","%d SYSTEMS     /     %d GAMES","%d SISTEMAS     /     %d JUEGOS","%d SYSTÈMES     /     %d JEUX","%d SYSTEME     /     %d SPIELE"};
 snprintf(b,sizeof b,systemCounts[uiLang],systems,total);
 label(220,33,270,0,muted,b);statusBar(a);
 box(26,62,748,1,0x334054);
 if(styling){appearanceView(a);sRenderPresent(r);return;}
 if(videoStudio){videoView(a);sRenderPresent(r);return;}
 if(searching){
  label(28,91,234,2,a,*digits?digits:"Busca T9");
  label(273,91,501,0,muted,"2 ABC   3 DEF   4 GHI   5 JKL   6 MNO   7 PQRS   8 TUV   9 WXYZ");
 }
 else for(int i=0;i<4;i++){int x=30+i*191;label(x,90,170,1,i==tab?a:muted,tabs[i]);if(i==tab)box(x,109,i==2?149:i==1?97:90,3,a);}
 if(style[LAYOUT]&&list()&&count&&!searching&&tab!=3){
  alternateList(a);
 }else{
 artOffset=0;
 glass(429,129,346,280);glass(26,129,382,280);
 int featured=-1;
 if(count&&!list()&&tab==0){
  featured=first[pos];
 }
 if((!list()&&featured<0)||!count)planet(a);
 mediaPaused=page||diagnostic;
 showcover(list()&&count?rows[pos]:featured);
 if((list()||featured>=0)&&count&&!cover&&!videoFrame){
  int id=list()?rows[pos]:featured;
  if(id>=0)systemArt(a,games[id].system,0);else planet(a);
 }
 box(445,348,314,1,blend(panel,a,.28f));label(445,363,310,0,a,featured>=0?names[pos]:list()&&count?(sys>=0&&sys==fbSystem?"FBNeo":names[games[rows[pos]].system]):searching?"BUSCA T9":tab==3?"PERSONALIZAR":sys>=0?"CONSOLE":"COLEÇÃO");
 label(445,390,316,1,white,featured>=0?games[featured].name:list()&&count?games[rows[pos]].name:searching?"Resultados":tab==3?themes[skin]:sys>=0?names[sys]:!tab&&filter?filters[filter]:tabs[tab]);
 if(!count)label(36,164,372,1,muted,searching?"Nenhum resultado. B apaga.":filter?"Nenhum jogo. Y muda o filtro.":tab==1?"Use X na lista para favoritar":tab==2?"Abra um jogo para começar":"Atualize o índice no Mac");
 int carousel=featured>=0&&!compact;
 if(carousel)wheel(a);
 else for(int i=top;i<count&&i<top+visible;i++){
  int step=280/visible,y=129+(i-top)*step,mid=y+step/2,fg=i==pos?bg:white;
  if(i==pos){
   box(26,y,382,step-1,a);
   box(34,mid-8,3,16,bg);
  }else box(36,y+step-1,365,1,0x233046);
  int id=list()?rows[i]:0;
  const char*t=tab==3?options[settingIndex(i)]:list()?games[id].name:names[i];
  label(44,mid,list()&&!games[id].fav&&tab!=2?352:270,list()&&style[DENSITY]==0?0:1,fg,t);
  b[0]=0;
  if(tab==2){char path[600];snprintf(b,sizeof b,"%s",games[id].resume&&checkpoint(&games[id],path,sizeof path)?"SALVO":"ABRIR");}
  else if(tab==3&&netAvailable&&i==8)snprintf(b,sizeof b,"%s",classic?"Antigo":"Net");
  else if(tab==3&&netAvailable&&i==9)snprintf(b,sizeof b,"ONLINE");
  else if(tab==3&&i==1)snprintf(b,sizeof b,"%s",themes[skin]);
  else if(tab==3&&i==2)snprintf(b,sizeof b,"Editar");
  else if(tab==3&&i>=3&&i<=4)snprintf(b,sizeof b,"%s",yesno(i==2?moving:i==3?ball:dial));
  else if(tab==0&&sys<0&&!filter)snprintf(b,sizeof b,"%d",sizes[i]);
  else if(list()&&games[id].fav)snprintf(b,sizeof b,"FAV");
  if(*b)label(321,mid,76,0,i==pos?bg:a,b);
  if(tab==0&&!list()&&i==pos){for(int k=0;k<5;k++){box(390+k,mid-4+k,2,2,bg);box(390+k,mid+4-k,2,2,bg);}}
 }
 if(!carousel&&count>visible){box(414,129,3,278,panel);box(414,129+pos*252/(count-1),3,26,a);}
 }
 box(26,425,748,1,0x334054);
 label(28,446,640,0,muted,searching?"A Jogar    B Apagar    X Limpar    SELECT Opções":tab==2?"A Abrir / retomar    SELECT Control Studio    B Voltar":tab==3?"A Escolher    SELECT Testar controles    B Voltar":filter?"A Jogar    Y Filtro    SELECT Opções    B Voltar":list()?"A Jogar    X Favoritar    MENU Opções    SELECT Perfil    L/R Seções":tab==0?"A Abrir    X Busca    Y Filtro    MENU Vista    SELECT Ajustes":"A Escolher    B Voltar    ← → Seções");
 snprintf(b,sizeof b,"%d / %d",count?pos+1:0,count);label(667,446,124,0,a,b);
 if(quick&&count)quickView(a);
 if(popup&&count)studioView(&games[rows[pos]],a);
 if(page>=8)ssDraw(a);else if(page)dashboard(a);
 if(diagnostic){
  box(63,107,674,260,bg);box(63,107,674,4,a);
  label(90,158,610,2,white,"Teste de controles");
  label(90,221,615,1,a,sample);
  label(90,284,615,0,muted,"Orbit Go • Y = 4     0 = 23     SELECT = 6");
  label(90,325,615,0,white,"B   Voltar");
 }
 sRenderPresent(r);
}
static int action(int k){
 if(page>=8)return ssAction(k);
 if(styling){editAppearance(k);return 0;}
 if(videoStudio){videoAction(k);return 0;}
 if(k==8)k=2;
 if(k==9)k=5;
 if(quick){quickAction(k);return 0;}
 if(k==13&&!page&&!popup&&tab==0&&!list()){
  compact=!compact;if(!storeBrowse())compact=!compact;return 0;
 }
 if(!page&&list()&&count&&((!popup&&k==13)||(popup&&choice==0&&k==4))){
  popup=0;quick=1;quickRow=0;notice="";return 0;
 }
 if(k==13)k=6;
 // Keep shoulders distinct from D-pad and analog horizontal events.
 if(k==2||k==5){
  if(!page&&!popup&&!searching){
   filter=0;tab=(tab+(k==2?3:1))%4;sys=-1;pos=top=0;rebuild();return 0;
  }
  k=k==2?30:31;
 }
 if(page)return pageAction(k);
 if(!popup&&!list()&&tab==0&&(k==0||k==6)){
  if(k==0){searching=1;digits[0]=0;}else tab=3;
  pos=top=0;rebuild();return 0;
 }
 if(popup&&(k==30||k==31)){popup=0;cursor=0;notice="";page=k==30?4:5;readInfo(&games[rows[pos]]);return 0;}
 if(!popup&&k==7){searching=filter=0;digits[0]=0;sys=-1;tab=2;pos=top=0;rebuild();return 0;}
 if(!popup&&keypad(k)>=0){
  if(!searching){tab=0;filter=0;sys=-1;digits[0]=0;searching=1;}
  size_t n=strlen(digits);if(n<sizeof digits-1){digits[n]='0'+keypad(k);digits[n+1]=0;}
  pos=top=0;rebuild();return 0;
 }
 if(searching&&!popup){
  if(k==3||k==0){size_t n=strlen(digits);if(n&&k==3)digits[n-1]=0;else digits[0]=0;
   if(!digits[0])searching=0;
   pos=top=0;rebuild();return 0;}
  if(k==30||k==31){searching=0;digits[0]=0;}
  if(k==4)return 0;
 }
 if(popup){
  Game*g=&games[rows[pos]];notice="";
  if(k==3||k==6){confirmReset=0;popup=0;rebuild();return 0;}
  if(k==29||k==32){choice=(choice+(k==29?9:1))%10;confirmReset=0;return 0;}
  if(choice==3&&k==4){
   videoOff=!videoOff;
   if(videoOff){FILE*f=fopen("video.off","w");if(f)fclose(f);}else unlink("video.off");
   coverid=-2;notice=videoOff?"Vídeos desligados":"Vídeos ligados";return 0;
  }
  studioEdit(g,k);
  if(k==1||(k==0&&(choice==3||choice==4))){
   if(choice==0){g->control=(g->control+1)%5;if(g->control!=4){g->flip=0;}if(g->control==4){if(!g->rotate)g->rotate=1;if(!g->flip)g->flip=!strncasecmp(g->path,"nes/",4)?7:1;}}
   if(choice==1)g->rotate=(g->rotate+1)%3;
   if(choice==2){g->flip=(g->flip+1)%9;if(g->flip)g->control=4;}
   if(choice>=3&&choice<=4){
    fetchInfo=0;batch=k==0;unlink("media.progress");notice="Procurando mídia...";draw();
    scraping=fork();
    if(scraping==0){
     execl("/bin/sh","sh","scrape.sh",choice==3?(batch?"import":"local"):(batch?"batch":"online"),g->path,(char*)NULL);
     _exit(7);
    }
    if(scraping<0){scraping=0;notice="Erro ao abrir scraper";}
    else notice="Procurando mídia...   B Cancelar";
   }else if(!save(3))notice="Erro ao salvar";
  }return 0;
 }
 if(k==6&&tab==3){diagnostic=1;return 0;}
 if(k==6&&list()&&count){popup=1;choice=0;notice="";return 0;}
 if(k==4&&!tab){sys=-1;filter=(filter+1)%6;pos=top=0;rebuild();return 0;}

 if(k==30||k==31){
  if(count&&tab!=3){
   int step=list()&&count>10?10:1;
   pos=(pos+count+(k==30?-step:step))%count;scrollList();
  }
 }
 else if(k==3){
  if(filter){filter=pos=top=0;}else if(sys>=0){pos=sys;sys=-1;top=0;}
  else if(tab){tab=pos=top=0;}
  else {save(2);return 1;}
 }else if(count){
  if(k==29||k==32)pos=(pos+count+(k==29?-1:1))%count;
  if(k==29||k==32||k==2||k==5){scrollList();return 0;}
  if(k==0&&list()){Game*g=&games[rows[pos]];g->fav^=1;nfav+=g->fav?1:-1;stars[g->system]+=g->fav?1:-1;if(pinMember[rows[pos]]&&g->system!=pinSystem)stars[pinSystem]+=g->fav?1:-1;if(portMember[rows[pos]]&&g->system!=portsSystem)stars[portsSystem]+=g->fav?1:-1;if(fbMember[rows[pos]]&&g->system!=fbSystem)stars[fbSystem]+=g->fav?1:-1;if(!save(0))return 2;
   if(sorting==3&&tab!=2){int id=rows[pos];orderGames();rebuild();for(int z=0;z<count;z++)if(rows[z]==id){pos=z;break;}}}
  if(k==1){
   if(tab==3){
    int opt=settingIndex(pos);
    if(opt==13){videoStudio=1;videoRow=0;notice="";return 0;}
    if(pos==(netAvailable?10:8)){page=6;cursor=0;notice="";return 0;}
    if(pos==11&&netAvailable){readCores();page=7;cursor=0;notice="";return 0;}
    if(pos==8&&netAvailable){
     if(classic){if(!unlink("classic.mode"))classic=0;}
     else{FILE*f=fopen("classic.mode","w");if(f){fclose(f);classic=1;}}
     return 0;
    }
    if(pos>=5&&pos<=7){page=pos-4;cursor=page==2?led:0;notice="";return 0;}if(pos>0&&pos<5){if(pos==1)skin=(skin+1)%25;if(pos==2){styling=1;styleRow=0;previousSkin=skin;preset=0;notice="";memcpy(previous,style,sizeof style);return 0;}if(pos==3)ball=!ball;if(pos==4)dial=!dial;save(2);if(pos==3||pos==4)return 44;}else {save(2);return pos==0?43:pos==9&&netAvailable?45:1;}}
   else if(sys<0&&!tab&&!filter&&!searching){sys=pos;pos=top=0;}
   else{
    int id=rows[pos],j=0;while(j<nrecent&&recent[j]!=id)j++;
    if(j==nrecent&&nrecent<30)nrecent++;
    if(j==30)j--;
    memmove(recent+1,recent,j*sizeof(int));recent[0]=id;
    if(tab==2)pos=0;
    if(searching){sys=games[id].system;pos=0;for(int j=0;j<total&&order[j]!=id;j++)if(games[order[j]].system==sys)pos++;}
    if(!save(1)||!save(2))return 2;
    FILE*engine=fopen("engine","w");if(!engine)return 2;
    fprintf(engine,"%s\n",fbSystem>=0&&(sys==fbSystem||games[id].system==fbSystem)?"fbneo":"default");
    if(fclose(engine))return 2;
    FILE*settings=fopen("launch","w");if(!settings)return 2;
    Game g=games[id];fprintf(settings,"%d %d %d %d\n",g.rotate,g.flip,g.control,g.flags);fclose(settings);
    FILE*session=fopen("session","w");if(!session)return 2;
    fprintf(session,"%d %08x %d\n",g.resume&&eligible(&g),key(g.path),g.mouse);
    if(fclose(session))return 2;
    if(testing)puts(games[id].path);
    else {FILE*pick=fopen("/tmp/orbit-choice","w");if(!pick)return 2;fprintf(pick,"%s\n",games[id].path);if(fclose(pick))return 2;}
    return 42;
   }
  }
 }
 rebuild();return 0;
}
// Analog stick navigation uses hysteresis and a slow initial repeat.
static int axisDir[2];
static Uint32 axisNext[2];
static int axisEvent(int axis,int value){
 if(axis<0||axis>1)return -1;
 if(abs(value)<10000){axisDir[axis]=0;return -1;}
 if(abs(value)<18000)return -1;
 int dir=value<0?-1:1;
 if(axisDir[axis]==dir)return -1;
 axisDir[axis]=dir;axisNext[axis]=sGetTicks()+360;
 return axis?(dir<0?29:32):(dir<0?30:31);
}
static int axisRepeat(void){
 Uint32 now=sGetTicks();
 for(int axis=0;axis<2;axis++)if(axisDir[axis]&&SDL_TICKS_PASSED(now,axisNext[axis])){
  axisNext[axis]=now+110;
  return axis?(axisDir[axis]<0?29:32):(axisDir[axis]<0?30:31);
 }
 return -1;
}
static void *sym(void*h,const char*n){void*p=dlsym(h,n);if(!p){fprintf(stderr,"%s\n",dlerror());exit(2);}return p;}
int main(int argc,char**argv){
 setvbuf(stderr,NULL,_IONBF,0);
 videoOff=!access("video.off",F_OK);fprintf(stderr,"Orbit 0.12 init\n");
 netAvailable=access("../OrbitNet/net.sh",R_OK)==0;classic=!netAvailable||access("classic.mode",F_OK)==0;
 led=sensor("lights");if(led<0||led>4)led=0;readTuning();
 if(load()){perror("index.tsv");return 2;}
 fprintf(stderr,"index: %d games, %d systems\n",total,systems);
 loadTitles();readAppearance();readVideo();initBrowse();srand((unsigned)time(NULL));rebuild();
 if(argc==2&&!strcmp(argv[1],"--probe"))return 0;
 if(argc==3&&!strcmp(argv[1],"--test")){testing=1;
  for(char*p=argv[2];*p;p++){int k=*p>='0'&&*p<='9'?(*p=='0'?23:20-3*((*p-'1')/3)+(*p-'1')%3):*p=='m'?13:*p=='<'?2:*p=='>'?5:*p=='w'?7:*p=='y'?4:*p=='s'?6:*p=='a'?1:*p=='x'?0:*p=='b'?3:*p=='r'?5:*p=='l'?2:*p=='h'?30:*p=='j'?31:*p=='d'?32:29;int v=action(k);if(v)return v;}
  printf("%d %d %d %d\n",tab,pos,count,nfav);return 0;
 }
#ifdef __APPLE__
 void*h=dlopen("SDL2.framework/SDL2",RTLD_NOW|RTLD_GLOBAL);

#else
 void*h=NULL;
 const char*video[]={"libSDL2-2.0.so.0","libSDL2.so","libSDL2.so.0","/usr/lib/libSDL2-2.0.so.0",NULL};
 for(int i=0;video[i]&&!h;i++){h=dlopen(video[i],RTLD_NOW|RTLD_GLOBAL);if(!h)fprintf(stderr,"%s\n",dlerror());}
#endif
 if(!h){fprintf(stderr,"SDL2 unavailable\n");return 2;}
#define LINK(n) s##n=sym(h,"SDL_"#n);
 API(LINK)
 if(!loadFace())return 2;
 fprintf(stderr,"SDL init\n");
 if(sInit(SDL_INIT_VIDEO|SDL_INIT_JOYSTICK)){fprintf(stderr,"init: %s\n",sGetError());return 2;}
 int preview=argc>1;
 SDL_Window*w=sCreateWindow("Orbit Go",0,0,preview?W:0,preview?H:0,preview?SDL_WINDOW_HIDDEN:SDL_WINDOW_FULLSCREEN_DESKTOP);
 if(!w){fprintf(stderr,"window: %s\n",sGetError());return 2;}
 fprintf(stderr,"window created\n");
 r=sCreateRenderer(w,-1,(preview||getenv("ORBIT_SOFTWARE"))?SDL_RENDERER_SOFTWARE:(SDL_RENDERER_ACCELERATED|SDL_RENDERER_PRESENTVSYNC));
 if(!r)r=sCreateRenderer(w,-1,0);
 #ifdef __APPLE__
 void*images=dlopen("SDL2_image.framework/SDL2_image",RTLD_LAZY);
#else
 void*images=dlopen("/sdcard/bin/AGSG_CCF_FE/libs/libSDL2_image-2.0.so.0",RTLD_LAZY);
#endif
 if(images)imageLoad=dlsym(images,"IMG_Load");else fprintf(stderr,"Image loader: %s\n",dlerror());
 if(!r){fprintf(stderr,"%s\n",sGetError());return 2;}
 fprintf(stderr,"renderer ready\n");sRenderSetLogicalSize(r,W,H);sShowCursor(0);
 for(int j=0;j<sNumJoysticks();j++)sJoystickOpen(j);
 if(preview&&argc==3&&total){
  sys=0;tab=filter=pos=top=0;rebuild();
  if(!strcmp(argv[2],"tron")||!strcmp(argv[2],"clip"))skin=3;
  if(!strcmp(argv[2],"appearance")||!strcmp(argv[2],"appearance2")){skin=3;styling=1;styleRow=3;frame=!strcmp(argv[2],"appearance")?38:48;}
  if(!strcmp(argv[2],"wheel")){sys=-1;pos=systems>4?3:0;skin=3;compact=0;frame=44;rebuild();}
  if(!strcmp(argv[2],"video-studio")){videoStudio=1;videoAspect=2;videoBezel=2;style[LANG]=1;}
  if(!strcmp(argv[2],"cores")){readCores();page=7;cursor=0;}
  if(!strcmp(argv[2],"account")){ssRead();page=8;cursor=0;}
  if(!strcmp(argv[2],"wifi")){page=6;cursor=0;}
  if(!strcmp(argv[2],"scraper")){page=3;cursor=1;skin=15;}
  if(!strcmp(argv[2],"media"))page=5;
  if(!strcmp(argv[2],"studio")){popup=1;choice=2;games[0].control=4;games[0].flip=1;games[0].rotate=1;}
  if(!strcmp(argv[2],"t9")){action(19);action(21);action(14);action(17);action(19);}
 }
 fprintf(stderr,"drawing menu\n");draw();fprintf(stderr,"menu ready\n");
 if(preview&&argc==3&&!strcmp(argv[2],"video")&&movie){due=sGetTicks();draw();}
 if(preview&&argc==3&&!strcmp(argv[2],"clip")){
  startAt=sGetTicks();
  for(int j=0;j<120&&!videoFrame;j++){draw();usleep(20000);}
  if(!videoFrame)return 8;
 }
 if(preview){
  stopClip();
  unsigned char *pixels=malloc(W*H*3);if(sRenderReadPixels(r,NULL,SDL_PIXELFORMAT_RGB24,pixels,W*3))return 2;
  FILE*f=fopen(argv[1],"wb");if(!f)return 2;fprintf(f,"P6\n%d %d\n255\n",W,H);fwrite(pixels,3,W*H,f);fclose(f);return 0;
 }
 SDL_Event e;int result=0;
 Uint32 last=sGetTicks(),nextFrame=last;int dx=0,dy=0;
 while(1){
  if(scraping>0){
   int st=0;pid_t done=waitpid(scraping,&st,WNOHANG);
   if(done!=0){
    int code=done>0&&WIFEXITED(st)?WEXITSTATUS(st):7;
    notice=code==9?"Nada pendente neste trecho":code==0?"Mídia atualizada":code==3?"Mídia não encontrada":code==4?"Sistema sem fonte online":code==5?"Confira a rede e o relógio":"Erro ao buscar capa";
    if(page==8){notice=code==0?"Capas atualizadas":code==11?"Conta ou limite da API recusado":code==5?"Falha de rede":code==3?"Nenhuma capa encontrada":"Falha no scraper";}
    if(page==7){notice=code==0?"Instalado no RetroArch Net":code==9?"Core preservado":code==5?"Confira Wi-Fi e relógio":"Falha ao verificar arquivo ou gravar no SD";readCores();}
    if(page==6){wifiRefresh=1;if(code==0)updateProgress();else notice="Não foi possível testar a rede";}
    if(page==3&&code==0){
     if(cursor==2){save(2);sQuit();return 44;}
     loadTitles();orderGames();rebuild();updateProgress();
    }
    if(fetchInfo){readInfo(&games[rows[pos]]);notice=code==0?"Ficha atualizada":"Sem dados em gamelist.xml";fetchInfo=0;}
    if(batch&&code==0)updateProgress();scraping=0;coverid=-2;draw();
   }
  }
  Uint32 now=sGetTicks();
  int animate=!page&&!popup&&!diagnostic&&(stream>=0||*clipName||movie||(style[SCENE]&&(style[SCENE]<7||style[SCENE]>=10)&&(!style[ENERGY]||styling||now-last<8000)));
  if(animate&&SDL_TICKS_PASSED(now,nextFrame)){
   if(style[SCENE]&&(style[SCENE]<7||style[SCENE]>=10)&&(!style[ENERGY]||styling||now-last<8000))frame=(now/100)%100000;
   nextFrame=now+(stream>=0?(amount?4:82):110);draw();
  }
  now=sGetTicks();
  int wait=animate?(SDL_TICKS_PASSED(now,nextFrame)?1:(int)(nextFrame-now)):10000;
  if(axisDir[0]||axisDir[1]){if(wait>70)wait=70;}
  if(!sWaitEventTimeout(&e,scraping?300:wait)){
   int repeat=axisRepeat();
   if(repeat>=0&&!diagnostic&&!scraping){
    last=sGetTicks();result=action(repeat);if(result)break;draw();continue;
   }
   if(!animate&&!scraping)draw();
   if(scraping&&batch){updateProgress();draw();}
   continue;
  }
  int k=-1;
  if(e.type==SDL_JOYDEVICEADDED){sJoystickOpen(e.jdevice.which);continue;}
  if(e.type==SDL_JOYDEVICEREMOVED){axisDir[0]=axisDir[1]=0;continue;}
  if(e.type==SDL_QUIT){fprintf(stderr,"SDL quit event\n");break;}
  if(diagnostic){
   if(e.type==SDL_JOYBUTTONDOWN){
    if(e.jbutton.button==3)diagnostic=0;
    snprintf(sample,sizeof sample,"Controle %d   /   botão %u",e.jbutton.which,e.jbutton.button);
   }else if(e.type==SDL_MOUSEMOTION)snprintf(sample,sizeof sample,"Mouse %u   /   X %+d   Y %+d",e.motion.which,e.motion.xrel,e.motion.yrel);
   else if(e.type==SDL_MOUSEWHEEL)snprintf(sample,sizeof sample,"Roda   /   X %+d   Y %+d",e.wheel.x,e.wheel.y);
   else if(e.type==SDL_JOYAXISMOTION)snprintf(sample,sizeof sample,"Controle %d   /   eixo %u   valor %d",e.jaxis.which,e.jaxis.axis,e.jaxis.value);
   else if(e.type==SDL_KEYDOWN&&e.key.keysym.sym==SDLK_ESCAPE)diagnostic=0;
   else continue;
   draw();continue;
  }
  if(e.type==SDL_WINDOWEVENT&&e.window.event==SDL_WINDOWEVENT_EXPOSED)draw();
  if(e.type==SDL_JOYBUTTONDOWN){static int logged=0;k=e.jbutton.button;if(logged++<40)fprintf(stderr,"button %d\n",k);}
  if(e.type==SDL_JOYHATMOTION){
   int v=e.jhat.value;k=v&SDL_HAT_UP?29:v&SDL_HAT_DOWN?32:v&SDL_HAT_LEFT?30:v&SDL_HAT_RIGHT?31:-1;
  }
  if(e.type==SDL_JOYAXISMOTION&&e.jaxis.axis<2){
   k=axisEvent(e.jaxis.axis,e.jaxis.value);
  }
  if(e.type==SDL_MOUSEMOTION&&!popup){
   if(ball)dy+=invertY?-e.motion.yrel:e.motion.yrel;
   if(dial)dx+=invertX?-e.motion.xrel:e.motion.xrel;
   if(abs(dy)>=steps[speed]){k=dy>0?32:29;dy=0;}
   else if(abs(dx)>=steps[speed]){k=dx>0?32:29;dx=0;}
  }
  if(e.type==SDL_MOUSEWHEEL&&dial&&!popup&&e.wheel.y)k=e.wheel.y>0?29:32;
  if(e.type==SDL_KEYDOWN&&e.key.keysym.sym>=SDLK_0&&e.key.keysym.sym<=SDLK_9){
   int v=e.key.keysym.sym-SDLK_0;k=v?20-3*((v-1)/3)+(v-1)%3:23;
  }
  if(e.type==SDL_KEYDOWN)switch(e.key.keysym.sym){
   case SDLK_m:k=13;break;case SDLK_q:case SDLK_l:case SDLK_PAGEUP:k=2;break;
   case SDLK_w:case SDLK_r:case SDLK_PAGEDOWN:k=5;break;
   case SDLK_z:k=1;break;case SDLK_a:k=0;break;case SDLK_b:k=3;break;
   case SDLK_RSHIFT:case SDLK_LSHIFT:k=6;break;
   case SDLK_s:case SDLK_y:k=4;break;case SDLK_TAB:k=6;break;case SDLK_RETURN:k=7;break;case SDLK_ESCAPE:k=3;break;case SDLK_x:k=3;break;
   case SDLK_UP:k=29;break;case SDLK_DOWN:k=32;break;case SDLK_LEFT:k=30;break;case SDLK_RIGHT:k=31;break;
  }
  if(k<0)continue;
  if(scraping>0){
   if(k==3){kill(scraping,SIGTERM);waitpid(scraping,NULL,0);scraping=0;coverid=-2;notice="Busca cancelada";draw();}
   continue;
  }
  last=sGetTicks();result=action(k);if(result)break;draw();
 }
 if(scraping>0){kill(scraping,SIGTERM);waitpid(scraping,NULL,0);}
 stopClip();sQuit();return result==1?0:result;
}
