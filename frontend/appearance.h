// Single active font atlas. Each stored row omits transparent margins.
static int styling,styleRow,previousSkin,preset;
enum {FACE, SCALE, GLASS, SCENE, PACE, WEIGHT, ENERGY, STATUSMODE, LAYOUT, LANG, DENSITY, NSTYLE};
static int style[NSTYLE]={0,1,2,1,1,0,0},previous[NSTYLE];
static const int limits[NSTYLE]={25,5,5,19,3,2,2,3,5,5,3};
static const char*fontFiles[]={"space.font","oxanium.font","barlow.font","rajdhani.font","tektur.font","ibmplexmono.font","orbitron.font","rubik.font","audiowide.font","changa.font","saira.font","exo2.font","anton.font","jersey10.font","quantico.font","russoone.font","tomorrow.font","vt323.font","bangers.font","pressstart2p.font","silkscreen.font","electrolize.font","cousine.font","librebaskerville.font","pixelifysans.font"};
static int readPacked(FILE*f){
 for(int layer=0;layer<((int[]){1,2,3,1,3}[style[SCALE]])*3;layer++){
  for(int n=0;n<228;n++){
   int w=fgetc(f),h=fgetc(f);
   if(w<0||w>48||h<0||h>48)return 0;
   unsigned char*g=atlas[layer%3][n];
   memset(g,0,2306);g[0]=w;g[1]=h;
   for(int y=0;y<h;y++){
    int x=fgetc(f),len=fgetc(f);
    if(x<0||len<0||x+len>w||fread(g+2+y*48+x,1,len,f)!=(size_t)len)return 0;
   }
  }
 }
 return 1;
}
static int loadFace(void){
 FILE*f=fopen(fontFiles[style[FACE]],"rb");
 if(f){int ok=readPacked(f);fclose(f);if(ok)return 1;}
 style[FACE]=0;style[SCALE]=1;
 f=fopen("orbit.atlas","rb");if(!f)return 0;
 int ok=fread(atlas,1,sizeof atlas,f)==sizeof atlas;fclose(f);return ok;
}
static void readAppearance(void){
 FILE*f=fopen("appearance.cfg","r");
 if(!f){if(!moving)style[SCENE]=0;return;}
 int vals[NSTYLE]={0},ok=1;
 for(int i=0;i<NSTYLE;i++){int rc=fscanf(f,"%d",vals+i);if(i>=STATUSMODE&&rc==EOF)break;if(rc!=1||vals[i]<0||vals[i]>=limits[i]){ok=0;break;}}
 fclose(f);if(ok)memcpy(style,vals,sizeof style);
 moving=style[SCENE]!=0;
}
static int saveAppearance(void){
 FILE*f=fopen("appearance.tmp","w");if(!f)return 0;
 for(int i=0;i<NSTYLE;i++)fprintf(f,"%d ",style[i]);
 int bad=ferror(f);return !fclose(f)&&!bad&&!rename("appearance.tmp","appearance.cfg");
}
static void editAppearance(int k){
 notice="";
 if(k==3||k==6){
  if(!saveAppearance()){notice="Falha ao salvar. START cancela.";return;}
  moving=style[SCENE]!=0;save(2);styling=0;return;
 }
 if(k==7){skin=previousSkin;memcpy(style,previous,sizeof style);loadFace();styling=0;return;}
 if(k==29||k==32){styleRow=(styleRow+(k==29?NSTYLE:1))%(NSTYLE+1);return;}
 if(styleRow==NSTYLE && (k==1||k==30||k==31||k==2||k==5)){
  preset=(preset+((k==30||k==2)?6:1))%7;
  if(preset){
   static const int palettes[]={0,3,1,2,5,8,14};
   static const int looks[][11]={
    {0},{6,1,3,2,1,0,1,0,4,0},{2,1,2,8,0,0,1,0,1,0},
    {22,1,1,7,0,0,1,0,0,0},{5,0,3,14,0,0,1,0,3,0},
    {19,1,2,11,1,0,1,0,2,0},{0,1,2,4,0,0,1,0,0,0}
   };
   skin=palettes[preset];
   int lang=style[LANG],density=style[DENSITY];
   memcpy(style,looks[preset],sizeof style);style[LANG]=lang;style[DENSITY]=density;
   if(!loadFace())notice="Fonte indisponível";
  }
  return;
 }
 preset=0;
 if(k==0){int defaults[NSTYLE]={0,1,2,1,1,0,0};memcpy(style,defaults,sizeof style);}
 else if(k==1||k==30||k==31||k==2||k==5){
  int n=limits[styleRow];style[styleRow]=(style[styleRow]+(k==30||k==2?n-1:1))%n;
 }else return;
 if(k==0||styleRow<=SCALE){
  int face=style[FACE],scale=style[SCALE];
  if(!loadFace()||face!=style[FACE]||scale!=style[SCALE])notice="Fonte indisponível";
 }
}
static void glass(int x,int y,int w,int h){
 sSetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);
 sSetRenderDrawColor(r,panel>>16,panel>>8,panel,255-style[GLASS]*51);
 SDL_Rect q={sx(x),sy(y),sx(w),sy(h)};sRenderFillRect(r,&q);
 sSetRenderDrawBlendMode(r,SDL_BLENDMODE_NONE);
}
static void backdrop(int a){
 if(!style[SCENE])return;
 unsigned tick=frame*(1+style[PACE]);
 for(int i=0;i<48;i++){
  int t=blend(bg,a,.10f*i/48.f);
  box(0,124+i*7,800,7,t);
 }
 int scene=style[SCENE];
 if(scene==4||scene==7){
  for(int x=0;x<800;x+=5){
   float phase=scene==4?tick*.021f:0;
   int y=265+58*sinf(x*.017f+phase)+28*sinf(x*.039f-phase);
   if(scene==7)box(x,y,5,425-y,blend(bg,a,.22f));
   else for(int j=0;j<8;j++)box(x,y+j*15,5,15,blend(bg,a,.04f*(8-j)));
   int ridge=350+40*cosf(x*.023f+phase);
   box(x,ridge,5,425-ridge,blend(bg,a,.09f));
  }
 }else if(scene==5||scene==6){
  for(int j=0;j<85;j++){
   int t=(tick*(1+j%3)+j*43)%300;
   int x=scene==5?j*193%800:400+(j*193%800-400)*t/300;
   int y=scene==5?123+t:273+(j*137%300-150)*t/300;
   box(x,y,2,scene==5?8+j%16:2+t/85,blend(bg,a,.16f+.38f*t/300));
  }
 }else if(scene==8){
  for(int y=-88;y<=88;y++){
   int w=sqrtf(7744-y*y);
   if(y<0||y%9>2)box(400-w,237+y,2*w,1,blend(bg,0xff8855,.58f-y*.003f));
  }
  for(int j=0;j<100;j++){int h=13+j*73%91;box(j*8,425-h,8,h,blend(bg,a,.12f));}
 }else if(scene==9){
  for(int j=0;j<46;j++){
   int x=j*181%721,y=130+j*97%260,c=blend(bg,a,.32f);
   box(x,y,65,1,c);box(x+65,y,1,28,c);box(x+63,y+26,5,5,c);
  }
 }
 if(scene>=16){
  for(int j=0;j<36;j++){
   int c=blend(bg,a,.22f);
   sSetRenderDrawColor(r,c>>16,c>>8,c,255);
   if(scene==16){
    int x=(j*83+tick*5)%800;
    sRenderDrawLine(r,sx(x),sy(130),sx((x+130)%800),sy(410));
   }else if(scene==17){
    int h=8+75*fabsf(sinf(j*.35f+tick*.08f));
    box(j*22,420-h,10,h,blend(bg,a,.15f+.20f*j/36));
   }else{
    float t=j*.39f+tick*.05f,rad=25+j*4;
    box(400+rad*cosf(t),273+rad*.65f*sinf(t),4,4,c);
   }
  }
 }
 if(scene>=10&&scene<16){
  for(int j=0;j<24;j++){
   int x=0,y=0,c=blend(bg,a,.18f+.15f*(j%4)/4.f);
   sSetRenderDrawColor(r,c>>16,c>>8,c,255);
   if(scene==10||scene==12){
    int rad=12+((j*7+tick)%210);
    if(scene==12&&j%3)continue;
    for(int k=0;k<16;k++){
     float u=k*.392699f,v=(k+1)*.392699f;
     sRenderDrawLine(r,512+rad*cosf(u),345+rad*.55f*sinf(u),512+rad*cosf(v),345+rad*.55f*sinf(v));
    }
   }else if(scene==11){
    int h=8+65*(1+sinf(j*.7f+tick*.10f));
    box(j*16,410-h,6,h,c);
   }else if(scene==13){
    y=300+38*sinf(j*.12f+tick*.045f);
    for(int k=1;k<7;k++)box(j*17,y+k*15,13,1,c);
   }else if(scene==14){
    x=(j*173)%790;y=125+(j*83)%270;
    if(j%3==0)box(x,y,4,4,c);
    box(x,y,1,1,c);box(x+sin(tick*.03+j)*8,y+cos(tick*.03+j)*8,2,2,c);
    if(j<47) sRenderDrawLine(r,sx(x),sy(y),sx(((j+1)*173)%790),sy(125+((j+1)*83)%270));
   }else{
    int y2=145+((j*11+tick*3)%250);
    box(15*j,y2,10,2,c);box(15*j,y2+5,6,1,c);
   }
  }
 }
 if(style[SCENE]==1||style[SCENE]==2){
  for(int j=0;j<95;j++){
   int x=(j*193+tick/(1+j%4))%800,y=(j*j*41+17*j)%347+117;
   int c=blend(bg,a,.18f+.43f*((tick/2+j*11)%32)/32.f);
   box(x,y,1+(j%3==0),1+(j%3==0),c);
   if(j%17==0){box(x-2,y,6,1,c);box(x,y-2,1,6,c);}
  }
 }
 if(style[SCENE]==2){
  int c=blend(bg,a,.32f);sSetRenderDrawColor(r,c>>16,c>>8,c,255);
  for(int j=-12;j<=12;j++)sRenderDrawLine(r,512+j*18,311,512+j*110,600);
  for(int i=0;i<14;i++){
   float t=((i*32+tick*2)%448)/448.f;
   box(0,243+224*t*t,800,1,blend(bg,a,.13f+.3f*t));
  }
 }else if(style[SCENE]==3){
  for(int j=0;j<13;j++){
   int c=blend(bg,a,.18f+j*.016f);sSetRenderDrawColor(r,c>>16,c>>8,c,255);
   int y=0;
   for(int x=0;x<=1024;x+=16){
    int h=357+j*10+76*sinf(x*.006f+tick*.018f+j*.1f)+39*cosf(x*.012f-tick*.025f);
    if(x)sRenderDrawLine(r,x-16,y,x,h);
    y=h;
   }
  }
 }
}
static void appearanceView(int a){
 static const char*keys[]={"Fonte","Tamanho","Transparência","Fundo","Velocidade","Texto forte","Economia","Indicadores","Layout","Idioma","Densidade da lista","Coleção de skins"};
 static const char*values[][25]={{"Space Grotesk","Oxanium","Barlow","Rajdhani","Tektur","Plex Mono","Orbitron","Rubik","Audiowide","Changa","Saira","Exo 2","Anton","Jersey 10","Quantico","Russo One","Tomorrow","VT323","Bangers","Press Start 2P","Silkscreen","Electrolize","Cousine","Libre Baskerville","Pixelify Sans"},{"Pequeno","Médio","Grande","Mini","Extra grande"},{"0%","20%","40%","60%","80%"},{"Parado","Estrelas","Grade neon","Ondas","Aurora","Chuva","Dobra","Serra","Pôr do sol","Circuito","Órbita","Pulso","Radar","Marés","Constelação","Sinal","Laser","Espectro","Vórtice"},{"Lenta","Normal","Rápida"},{"Não","Sim"},{"Não","Sim"},{"Ícones","Texto","Ícones + %"},{"Dividido","Arte à esquerda","Cartões","Lista ampla","Cinema"},{"Português","English","Español","Français","Deutsch"},{"Compacta","Confortável","Espaçada"},{"Personalizada","TRON","Âmbar CRT","Papel","Terminal","Arcade","Aurora"}};
 label(28,91,405,1,a,"Aparência");
 label(452,91,320,0,muted,"PRÉVIA AO VIVO");
 glass(26,123,398,290);glass(444,123,330,290);
 for(int i=0;i<NSTYLE;i++){
  int y=138+i*25,fg=i==styleRow?bg:white;
  if(i==styleRow)box(26,y-13,398,27,a);
  label(39,y,181,1,fg,keys[i]);label(225,y,195,1,i==styleRow?bg:a,values[i][i==NSTYLE?preset:style[i]]);
 }
 label(461,151,303,0,a,"BIBLIOTECA     /     PRÉVIA");
 label(461,200,305,1,white,"Órbita lunar");
 box(456,225,306,40,a);
 label(466,245,285,1,bg,"Horizonte azul");
 label(461,291,303,1,white,"Corrida estelar");
 label(461,367,306,0,a,(!style[SCENE]||style[SCENE]==7||style[SCENE]==8||style[SCENE]==9)?"Fundo fixo":style[ENERGY]?"Pausa após 8 s sem uso":"Animação contínua");
 label(26,445,750,0,muted,*notice?notice:"← → Ajustar     X Padrão     B Salvar     START Cancelar");
}
