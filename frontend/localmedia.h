#include <fcntl.h>
#include <errno.h>
#include <poll.h>
static pid_t decoder;
static int stream=-1,amount,artW,artH;
static Uint32 startAt;
static char clipName[1200];
static SDL_Texture *videoFrame;
static SDL_Surface*(*imageLoad)(const char*);
static void stopClip(void){
 if(stream>=0)close(stream);
 if(decoder>0){kill(decoder,SIGTERM);waitpid(decoder,NULL,0);}
 if(videoFrame)sDestroyTexture(videoFrame);
 decoder=0;stream=-1;videoFrame=NULL;amount=0;clipName[0]=0;
}
static void startClip(void){
 int fd[2];if(pipe(fd)){clipName[0]=0;return;}
 fcntl(fd[0],F_SETFL,O_NONBLOCK);
 decoder=fork();
 if(!decoder){
  close(fd[0]);dup2(fd[1],1);close(fd[1]);
  #ifdef __APPLE__
  execl("./sample-player","sample-player",clipName,(char*)NULL);
#else
  execl("/tmp/orbit-preview","orbit-preview",clipName,(char*)NULL);
#endif
  _exit(127);
 }
 close(fd[1]);stream=fd[0];clipName[0]=0;
 if(decoder<0)stopClip();
}
static void tickClip(void){
 if(*clipName&&SDL_TICKS_PASSED(sGetTicks(),startAt))startClip();
 static unsigned short buf[320*240];
 if(stream<0)return;
 Uint32 limit=sGetTicks()+7;
 while(amount<sizeof buf){
  ssize_t n=read(stream,(char*)buf+amount,sizeof buf-amount);
  if(n<0&&(errno==EAGAIN||errno==EINTR)){
   if(!amount||SDL_TICKS_PASSED(sGetTicks(),limit))return;
   struct pollfd p={stream,POLLIN,0};if(poll(&p,1,2)<=0)return;
   continue;
  }
  if(n<=0){stopClip();return;}amount+=n;
 }
 amount=0;
 SDL_Surface*v=sCreateRGBSurfaceFrom(buf,320,240,16,640,0xf800,0x7e0,31,0);
 if(v){
  SDL_Texture*t=sCreateTextureFromSurface(r,v);sFreeSurface(v);
  if(t){if(videoFrame)sDestroyTexture(videoFrame);videoFrame=t;}
 }
}
static void localArt(Game*g){
 char name[768],path[1200];artW=240;artH=208;
 if(strlen(g->path)>=sizeof name)return;
 strcpy(name,g->path);char*stem=strrchr(name,'/');if(!stem)return;
 *stem++=0;char*dot=strrchr(stem,'.');if(dot)*dot=0;
 const char*root="/sdcard/Games";
#ifdef __APPLE__
 root="/Volumes/atari/Games";
#endif
 if(!videoOff){
  snprintf(clipName,sizeof clipName,"%s/%s/videos/%s.mp4",root,name,stem);
  if(access(clipName,R_OK))snprintf(clipName,sizeof clipName,"%s/%s/videos/%s-video.mp4",root,name,stem);
  if(access(clipName,R_OK))clipName[0]=0;
  startAt=sGetTicks()+900;
 }
 if(!imageLoad)return;
 const char*dirs[]={"boxart","images","screenshots","media/box2dfront"};
 const char*ext[]={".png",".jpg",".jpeg","-image.png"};
 for(int i=0;i<4;i++)for(int j=0;j<4;j++){
  snprintf(path,sizeof path,"%s/%s/%s/%s%s",root,name,dirs[i],stem,ext[j]);
  if(access(path,R_OK))continue;
  SDL_Surface*v=imageLoad(path);
  if(v){cover=sCreateTextureFromSurface(r,v);artW=v->w;artH=v->h;sFreeSurface(v);if(cover)return;}
 }
}
static void renderArt(void){
 if(!popup&&!mediaPaused)tickClip();
 if(videoFrame){SDL_Rect dst={648+artOffset,167,344,258};sRenderCopy(r,videoFrame,NULL,&dst);}
 if(!cover)return;
 int w=videoFrame?98:336,h=videoFrame?124:282;
 if(artW*h>artH*w)h=w*artH/artW;else w=h*artW/artH;
 SDL_Rect dst={videoFrame?562+(98-w)/2:574+(416-w)/2,videoFrame?425-h:166+(282-h)/2,w,h};
 dst.x+=artOffset;
 if(videoFrame){SDL_Rect edge={dst.x-3,dst.y-3,w+6,h+6};sSetRenderDrawColor(r,8,12,20,255);sRenderFillRect(r,&edge);}
 sRenderCopy(r,cover,NULL,&dst);
}
