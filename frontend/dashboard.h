// Dashboard reads only local telemetry. Missing sensors stay unknown.
#include <time.h>
#include <ifaddrs.h>
#include <netinet/in.h>
#include <net/if.h>
static int page,cursor,led,fetchInfo,wifiRefresh;
static char details[6][512];
static const char*leds[]={"Automático","Essenciais","Arcade","Pinball","Completo"};
static const char*media[]={"Importar este jogo","Importar sistema","Buscar capa online","Buscar até 20 capas","Vídeos locais","Atualizar ficha"};
static const char*heading[]={"","Arcade Explorer","LED Studio","Scraper de jogos e capas","Game Info","Media Center","Wi-Fi","Cores ARMv7"};
static int sensor(const char*path){
 FILE*f=fopen(path,"r");int n=-1;
 if(f){if(fscanf(f,"%d",&n)!=1)n=-1;fclose(f);}return n;
}
static int wifiLink(void){
 struct ifaddrs *list=NULL;if(getifaddrs(&list))return -1;
 int found=0,up=0,ip=0;
 for(struct ifaddrs*p=list;p;p=p->ifa_next){
  if(!p->ifa_name||strcmp(p->ifa_name,"wlan0"))continue;
  found=1;if(p->ifa_flags&IFF_UP)up=1;
  if(p->ifa_addr&&p->ifa_addr->sa_family==AF_INET&&(p->ifa_flags&IFF_UP))ip=1;
 }
 freeifaddrs(list);
 int carrier=sensor("/sys/class/net/wlan0/carrier");
 if(!found)return -1;
 return up&&ip&&carrier!=0?1:0;
}
static void statusBar(int a){
 static char clock[16]="--:--",bat[20]="--";
 static int power=-1,wifi=-1;static Uint32 next;
 if(wifiRefresh||!next||SDL_TICKS_PASSED(sGetTicks(),next)){wifiRefresh=0;
  next=sGetTicks()+10000;
  power=sensor("/sys/class/power_supply/battery/capacity");
  if(power<0)power=sensor("/sys/class/power_supply/axp20x-battery/capacity");
  if(power<0)power=sensor("/sys/class/power_supply/BAT0/capacity");
  wifi=wifiLink();
  if(power<0||power>100){power=-1;strcpy(bat,"?");}else snprintf(bat,sizeof bat,"%d%%",power);
  time_t now=time(NULL);struct tm*t=localtime(&now);
  if(t&&t->tm_year>=120)strftime(clock,sizeof clock,"%H:%M",t);
 }
 if(style[STATUSMODE]==1){
  char msg[100];snprintf(msg,sizeof msg,"WI-FI %s    BAT %s    %s",wifi==1?"ON":wifi==0?"OFF":"?",bat,clock);
  label(502,33,276,0,a,msg);return;
 }
 int x=style[STATUSMODE]==2?569:621,c=wifi==1?a:muted;
 for(int j=0;j<3;j++){
  int radius=5+5*j;
  for(int i=-radius;i<=radius;i++)box(x+i,40-radius+i*i/(3*radius),2,2,c);
 }
 box(x-1,39,4,4,c);
 if(wifi==0)for(int i=0;i<21;i++)box(x-11+i,23+i,2,3,0xff7386);
 if(wifi<0)label(x+17,33,13,0,white,"?");
 x+=40;c=power>=0&&power<20?0xff7386:a;
 box(x,25,32,16,c);box(x+2,27,28,12,bg);box(x+32,30,3,6,c);
 if(power>0)box(x+4,29,(power*24+99)/100,8,c);
 if(power<0)label(x+11,33,16,0,white,"?");
 if(style[STATUSMODE]==2)label(x+40,33,57,0,c,bat);
 label(714,33,66,0,white,clock);
}
static int maskOf(Game g){
 return g.flags|(g.rotate?8:0)|(g.flip?16:0)|(g.control==4?16:g.control?1<<(g.control-1):0);
}
static void readInfo(Game*g){
 char path[80];snprintf(path,sizeof path,"covers/%08x.info",key(g->path));
 memset(details,0,sizeof details);
 FILE*f=fopen(path,"r");
 if(f){for(int i=0;i<6&&fgets(details[i],512,f);i++)details[i][strcspn(details[i],"\r\n")]=0;fclose(f);}
 const char*m=metadata[g-games];
 if(m){const char*t=strchr(m,'\t');if(t){
  if(!*details[0])snprintf(details[0],512,"%.*s",(int)(t-m),m);
  if(!*details[2])snprintf(details[2],512,"%s",t+1);
 }}
}
static char coreName[512][80];
static int coreCount,installed[512];
static void readCores(void){
 coreCount=0;FILE*f=fopen("cores.idx","r");if(!f)return;
 char line[250],name[110],path[200];
 while(coreCount<512&&fgets(line,sizeof line,f)){
  if(sscanf(line,"%*s %*s %109s",name)!=1)continue;
  char*ext=strstr(name,"_libretro.so.zip");if(!ext||ext-name>70||strchr(name,'/'))continue;
  *ext=0;strcpy(coreName[coreCount],name);
  snprintf(path,sizeof path,"../OrbitNet/cores/%s_libretro.so",name);
  installed[coreCount++]=!access(path,R_OK);
 }
 fclose(f);if(cursor>=coreCount)cursor=0;
}
static void dashboard(int a){
 char buf[256];
 box(20,65,760,391,bg);box(26,70,748,2,a);
 label(40,100,370,2,a,heading[page]);
 if(page==7){
  snprintf(buf,sizeof buf,"%d / %d     RETROARCH NET",coreCount?cursor+1:0,coreCount);label(477,100,270,0,muted,buf);
  for(int i=cursor/9*9;i<coreCount&&i<cursor/9*9+9;i++){
   int y=146+i%9*31;
   if(cursor==i)box(38,y-15,720,30,a);
   label(51,y,486,1,cursor==i?bg:white,coreName[i]);
   label(570,y,172,0,cursor==i?bg:a,installed[i]?"Instalado":"Baixar");
  }
  label(43,430,713,0,a,*notice?notice:"A Baixar     L/R Página     B Voltar     Compatibilidade varia por core");
  return;
 }
 if(page==6){
  const char*opts[]={"Reconectar à rede salva","Testar internet"};
  for(int i=0;i<2;i++){
   if(i==cursor)box(38,142+i*63,720,49,a);
   label(52,166+i*63,690,1,i==cursor?bg:white,opts[i]);
  }
  label(48,300,700,0,white,"Usa a rede configurada no Atari. Nenhuma senha vai para o cartão.");
  label(48,345,700,0,muted,"Testa o endereço IP, o DNS, a data e o acesso ao Libretro.");
  label(44,414,714,0,a,*notice?notice:"A Executar    B Voltar");
  return;
 }
 if(page>=4)label(347,100,416,1,white,games[rows[pos]].name);
 if(page==3){
  const char*items[]={"Ler gamelist.xml e limpar nomes","Buscar títulos online","Restaurar nomes originais","Conta ScreenScraper"};
  const char*subtitle[]={"Usa os dados e nomes do cartão.","Baixa catálogos do Libretro. Wi-Fi necessário.","Volta aos títulos do índice, sem mudar as ROMs.","Configure a conta e baixe capas no aparelho."};
  for(int j=0;j<4;j++){
   int y=148+j*67;if(cursor==j)box(38,y-22,721,70,a);
   label(52,y,675,1,cursor==j?bg:white,items[j]);
   label(52,y+30,675,0,cursor==j?bg:muted,subtitle[j]);
  }
 }else if(page==4){
  Game g=games[rows[pos]];
  snprintf(buf,sizeof buf,"%s     /     %s     /     %s",names[g.system],*details[0]?details[0]:"Ano desconhecido",*details[1]?details[1]:"Sem gênero");
  label(44,153,710,1,white,buf);
  label(44,190,710,0,a,*details[2]?details[2]:"Sem fabricante cadastrado");
  for(int j=0;j<3;j++)label(44,234+32*j,710,0,white,j||*details[3]?details[3+j]:"A lê os dados do gamelist.xml deste sistema.");
  int m=maskOf(g);
  snprintf(buf,sizeof buf,"%s  %s  %s  %s  %s",m&1?"Spinner":"",m&2?"Paddle":"",m&4?"Trackball":"",m&8?"Vertical":"",m&16?"Pinball":"");
  label(44,350,710,1,a,m?buf:profiles[g.control]);label(44,385,710,0,muted,g.path);
 }else{
  for(int i=0;i<(page==5?6:5);i++){
   int y=152+i*44,fg=i==cursor?bg:white;
   if(i==cursor)box(36,y-18,727,37,a);
   label(52,y,480,1,fg,page==1?filters[i+1]:page==2?leds[i]:media[i]);buf[0]=0;
   if(page==1){int n=0;for(int j=0;j<total;j++)if(maskOf(games[j])&(1<<i))n++;snprintf(buf,sizeof buf,"%d jogos",n);}
   if(page==2&&i==led)strcpy(buf,"Menu ativo");
   if(page==5&&i==4)strcpy(buf,videoOff?"Não":"Sim");
   label(590,y,160,0,fg,buf);
  }
 }
 label(42,430,715,0,a,*notice?notice:page==3?"A Executar    B Cancelar / voltar":page==4?"A Atualizar ficha    → Media Center    B Voltar":page==5?"A Executar    B Voltar / cancelar    ← Game Info":page==2?"A Aplicar ao menu    B Voltar":"A Explorar    B Voltar");
}
static void fetch(Game*g,const char*mode){
 batch=!strcmp(mode,"batch")||!strcmp(mode,"import");
 fetchInfo=!strcmp(mode,"info");unlink("media.progress");
 notice="Buscando...    B Cancelar";
 scraping=fork();
 if(scraping==0){execl("/bin/sh","sh","scrape.sh",mode,g->path,(char*)NULL);_exit(7);}
 if(scraping<0){scraping=0;notice="Erro ao abrir scraper";}
}
static int pageAction(int k){
 notice="";
 if(k==3||k==6){page=0;return 0;}
 if(page==7){
  if(!coreCount)return 0;
  int delta=k==29?-1:k==32?1:k==30?-9:k==31?9:0;
  cursor=(cursor+delta+coreCount*10)%coreCount;
  if(k==1&&!installed[cursor]){
   batch=fetchInfo=0;notice="Baixando e verificando...";scraping=fork();
   if(!scraping){execl("/bin/sh","sh","scrape.sh","installcore",coreName[cursor],(char*)NULL);_exit(7);}
   if(scraping<0){scraping=0;notice="Erro ao iniciar download";}
  }
  return 0;
 }
 if(page==6){
  if(k==29||k==32)cursor=!cursor;
  if(k==1){
   batch=1;fetchInfo=0;unlink("media.progress");notice="Verificando conexão...";
   scraping=fork();
   if(!scraping){execl("/bin/sh","sh","scrape.sh",cursor?"wifi":"reconnect","all",(char*)NULL);_exit(7);}
   if(scraping<0){scraping=0;notice="Falha ao abrir teste";}
  }
  return 0;
 }
 if(page>=4&&(k==30||k==31)){page=9-page;cursor=0;readInfo(&games[rows[pos]]);return 0;}
 int n=page==3?4:page==5?6:5;
 if(k==29||k==32||(page==3&&(k==30||k==31)))cursor=(cursor+((k==29||k==30)?n-1:1))%n;
 if(k!=1)return 0;
 if(page==1){filter=cursor+1;tab=searching=pos=top=page=0;sys=-1;rebuild();}
 else if(page==2){
  FILE*f=fopen("lights.tmp","w");if(!f){notice="Erro ao salvar";return 0;}
  fprintf(f,"%d\n",cursor);if(fclose(f)||rename("lights.tmp","lights")){notice="Erro ao salvar";return 0;}
  led=cursor;save(2);return 44;
 }else if(page==3){
  if(cursor==3){ssRead();page=8;cursor=0;return 0;}
  if(total){fetch(&games[0],cursor==0?"titles":cursor==1?"catalog":"original");batch=1;}
 }
 else if(page==4||cursor==5)fetch(&games[rows[pos]],"info");
 else if(cursor==4){
  if(videoOff){if(!unlink("video.off"))videoOff=0;}
  else{FILE*f=fopen("video.off","w");if(f){fclose(f);videoOff=1;}}
  coverid=-2;
 }else{const char*modes[]={"local","import","online","batch"};fetch(&games[rows[pos]],modes[cursor]);}
 return 0;
}
