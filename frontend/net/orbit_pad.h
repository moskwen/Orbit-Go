// Included after udev_pads in the local RetroArch 1.22.2 udev joypad driver.
// The handheld SDL build numbers buttons differently from upstream udev.
#include <dlfcn.h>
#include <stdio.h>
static void *orbitSDL,*orbitStick;
static void (*orbitUpdate)(void);
static unsigned char (*orbitButton)(void*,int);
static void (*orbitClose)(void*);
static void (*orbitQuit)(unsigned);
static void orbitStart(void){
 int i,n;
 int (*init)(unsigned),(*count)(void),(*buttons)(void*);
 void*(*openStick)(int);
 if(orbitSDL)return;
 orbitSDL=dlopen("libSDL2-2.0.so.0",RTLD_NOW|RTLD_LOCAL);
 if(!orbitSDL)return;
#define ORBAPI(x,s) x=dlsym(orbitSDL,"SDL_" s);if(!x)return
 ORBAPI(init,"InitSubSystem");ORBAPI(count,"NumJoysticks");ORBAPI(buttons,"JoystickNumButtons");
 ORBAPI(openStick,"JoystickOpen");ORBAPI(orbitUpdate,"JoystickUpdate");
 ORBAPI(orbitButton,"JoystickGetButton");ORBAPI(orbitClose,"JoystickClose");
 ORBAPI(orbitQuit,"QuitSubSystem");
#undef ORBAPI
 if(init(0x200)!=0){orbitQuit=NULL;return;}
 n=count();
 for(i=0;i<n;i++){
  void*stick=openStick(i);if(!stick)continue;
  fprintf(stderr,"Orbit pad %d: %d buttons\n",i,buttons(stick));
  if(buttons(stick)>=33){orbitStick=stick;break;}
  orbitClose(stick);
 }
 fflush(stderr);
}
static void orbitStop(void){
 if(orbitStick)orbitClose(orbitStick);
 if(orbitQuit)orbitQuit(0x200);
 if(orbitSDL)dlclose(orbitSDL);
 orbitStick=orbitSDL=NULL;orbitQuit=NULL;
}
static void orbitPoll(void){
 int i;uint64_t bits=0;
 if(!orbitStick)return;
 orbitUpdate();
 for(i=0;i<33;i++)if(orbitButton(orbitStick,i))bits|=UINT64_C(1)<<i;
 udev_pads[0].buttons=bits;
}
