// Local ScreenScraper account editor.
static const char *ssFields[]={"Usuário ScreenScraper","Senha ScreenScraper","ID de desenvolvedor","Senha de desenvolvedor","Buscar capas da biblioteca"};
static char ssValues[4][129],ssEdit[129];
static int ssField,ssKey;
static const char ssKeys[]="abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 ._@-!#$%&*+?/:=,()[]^{}<>~`|;\\\"'";
static void ssRead(void){
 memset(ssValues,0,sizeof ssValues);
 FILE*f=fopen("screenscraper.cfg","r");if(!f)return;
 for(int i=0;i<4;i++){if(!fgets(ssValues[i],129,f)){memset(ssValues,0,sizeof ssValues);break;}ssValues[i][strcspn(ssValues[i],"\r\n")]=0;}
 fclose(f);
}
static int ssSave(void){
 FILE*f=fopen("screenscraper.tmp","w");if(!f)return 0;
 chmod("screenscraper.tmp",0600);
 for(int i=0;i<4;i++)if(fprintf(f,"%s\n",ssValues[i])<0){fclose(f);unlink("screenscraper.tmp");return 0;}
 int ok=!fclose(f)&&!rename("screenscraper.tmp","screenscraper.cfg");
 if(!ok)unlink("screenscraper.tmp");return ok;
}
static void ssDraw(int a){
 box(20,65,760,391,bg);box(26,70,748,2,a);
 label(40,100,700,2,a,page==8?"Conta ScreenScraper":"Teclado");
 if(page==8){
  for(int i=0;i<3;i++){
   int field=i==2?4:i;
   int y=145+i*60;if(cursor==i)box(38,y-19,720,38,a);
   label(50,y,410,1,cursor==i?bg:white,ssFields[field]);
   if(i<2)label(475,y,260,0,cursor==i?bg:muted,*ssValues[i]?"Configurado":"Vazio");
  }
  label(42,425,710,0,a,*notice?notice:"A Editar / executar    B Voltar");
 }else{
  char shown[129];int n=strlen(ssEdit);
  if(ssField==1||ssField==3){memset(shown,'*',n);shown[n]=0;}else strcpy(shown,ssEdit);
  label(42,137,710,1,white,shown);
  int total=sizeof(ssKeys)-1;
  for(int i=0;i<total;i++){
   int x=40+i%14*51,y=170+i/14*33;
   if(i==ssKey)box(x,y,46,30,a);
   char ch[2]={ssKeys[i]==' '?'_':ssKeys[i],0};
   label(x+13,y+15,32,1,i==ssKey?bg:white,ch);
  }
  label(40,432,720,0,a,"A Inserir    B Apagar    START Salvar    SELECT Cancelar");
 }
}
static int ssAction(int k){
 if(page==8){
  if(k==3||k==6){page=3;cursor=3;return 0;}
  if(k==29||k==32)cursor=(cursor+3+(k==29?-1:1))%3;
  if(k==1){
   if(cursor<2){ssField=cursor;strcpy(ssEdit,ssValues[ssField]);ssKey=0;page=9;}
   else if(!*ssValues[2]||!*ssValues[3])notice="Orbit precisa das credenciais do aplicativo.";
   else{
    batch=1;fetchInfo=0;unlink("media.progress");notice="Buscando capas...";scraping=fork();
    if(!scraping){execl("/bin/sh","sh","scrape.sh","ssbatch","all",(char*)NULL);_exit(7);}
    if(scraping<0){scraping=0;notice="Erro ao iniciar scraper";}
   }
  }
  return 0;
 }
 if(k==6){page=8;return 0;}
 if(k==7){
  char old[129];strcpy(old,ssValues[ssField]);strcpy(ssValues[ssField],ssEdit);
  if(ssSave()){page=8;notice="Conta salva no cartão";}else{strcpy(ssValues[ssField],old);notice="Erro ao salvar";}
  return 0;
 }
 if(k==3){size_t n=strlen(ssEdit);if(n)ssEdit[n-1]=0;return 0;}
 int n=sizeof(ssKeys)-1;
 if(k==29)ssKey=(ssKey+ n-14)%n;
 if(k==32)ssKey=(ssKey+14)%n;
 if(k==30||k==2)ssKey=(ssKey+n-1)%n;
 if(k==31||k==5)ssKey=(ssKey+1)%n;
 if(k==1){size_t len=strlen(ssEdit);if(len<127){ssEdit[len]=ssKeys[ssKey];ssEdit[len+1]=0;}}
 return 0;
}
