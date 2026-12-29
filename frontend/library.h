// Search is built on demand. No second copy of the ROM database is kept.
static char digits[25];
static int searching;
static int speed=1,invertX,invertY;
static const int steps[]={44,26,12};
static const char*speedNames[]={"Suave","Normal","Rápida"};
static int keypad(int btn){
 if(btn==23)return 0;
 if(btn>=14&&btn<=22)return 7-3*((btn-14)/3)+(btn-14)%3;
 return -1;
}
static int matches(const char*t){
 char code[1024];size_t n=0;
 while(*t&&n+1<sizeof code){
  unsigned c=codepoint(&t);
  if(c>=192&&c<=255)c="AAAAAAACEEEEIIIIDNOOOOOxOUUUUYPSaaaaaaaceeeeiiiidnoooooxouuuuypy"[c-192];
  if(c>='a'&&c<='z')c-=32;
  if(c>='A'&&c<='Z')code[n++]="22233344455566677778889999"[c-'A'];
  else if(c>='0'&&c<='9')code[n++]=c;
 }
 code[n]=0;return strstr(code,digits)!=NULL;
}
static int eligible(Game*g){
 const char*s=names[g->system];
 const char*safe[]={"NES","SNES","Gameboy","Gameboy Color","Gameboy Advance","Atari 2600","Sega Genesis","Sega Master System","Sega Game Gear",NULL};
 for(int i=0;safe[i];i++)if(!strcasecmp(s,safe[i]))return 1;
 return 0;
}
static int checkpoint(Game*g,char*path,size_t size){
 const char*name=strrchr(g->path,'/')+1;
 snprintf(path,size,"sessions/%08x/%s",key(g->path),name);
 char*dot=strrchr(path,'.');if(!dot)return 0;
 snprintf(dot,size-(size_t)(dot-path),".state.auto");
 struct stat st;return !stat(path,&st)&&st.st_size>0;
}
static void saveTuning(void){
 FILE*f=fopen("tuning.tmp","w");if(!f)return;
 fprintf(f,"%d %d %d\n",speed,invertX,invertY);
 if(!fclose(f))rename("tuning.tmp","tuning");
}
static void readTuning(void){
 FILE*f=fopen("tuning","r");if(!f)return;
 if(fscanf(f,"%d%d%d",&speed,&invertX,&invertY)!=3||speed<0||speed>2)speed=1;invertX=!!invertX;invertY=!!invertY;
 fclose(f);
}
