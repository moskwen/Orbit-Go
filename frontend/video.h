// Video Studio stores global gameplay preferences separately from launcher appearance.
static int videoStudio,videoRow,videoAspect,videoBezel;
static void readVideo(void){
 FILE*f=fopen("video.cfg","r");if(!f)return;
 int a=0,b=0;if(fscanf(f,"%d%d",&a,&b)==2&&a>=0&&a<7&&b>=0&&b<4){
  videoAspect=a;videoBezel=(a>=2&&a<=4)?b:0;
 }fclose(f);
}
static int saveVideo(void){
 FILE*f=fopen("video.tmp","w");if(!f)return 0;
 fprintf(f,"%d %d\n",videoAspect,videoBezel);
 int ok=!ferror(f);if(fclose(f))ok=0;
 return ok&&!rename("video.tmp","video.cfg");
}
static const char*aspectNames[]={"Padrão do RetroArch","Esticado","4:3","8:7","3:4 vertical","16:9","Original do core"};
static const char*bezelNames[]={"Sem moldura","Grafite","Neon","Âmbar"};
static int settingIndex(int i){
 if(netAvailable)return i;
 return i<8?i:i==8?10:i==9?12:13;
}
static void videoView(int a){
 label(28,91,500,1,a,"Video Studio");
 glass(26,123,398,290);glass(444,123,330,290);
 for(int i=0;i<2;i++){
  int y=166+i*56;
  if(videoRow==i)box(26,y-20,398,44,a);
  label(40,y,163,1,videoRow==i?bg:white,i?"Moldura":"Proporção");
  label(209,y,209,1,videoRow==i?bg:a,i?bezelNames[videoBezel]:aspectNames[videoAspect]);
 }
 label(40,310,368,0,muted,"Molduras disponíveis em 4:3, 8:7 e 3:4.");
 label(40,347,368,0,muted,"A moldura altera a proporção para 4:3 se necessário.");
 label(458,151,300,0,a,"PRÉVIA AO VIVO");
 box(458,180,302,177,0x111a26);
 int width=videoAspect==1?302:videoAspect==3?202:videoAspect==4?133:videoAspect==5?302:236;
 int x=458+(302-width)/2;
 int col=videoBezel==2?0x32e7e1:videoBezel==3?0xffac46:0x678091;
 if(videoBezel){box(458,180,302,177,0x1c2935);box(x-2,180,width+4,177,col);}
 box(x,180,width,177,0x26394c);
 label(x+5,268,width-10,0,muted,"Jogo");
 label(458,384,300,0,muted,"Aplicado ao iniciar pelo Orbit.");
 box(26,425,748,1,0x334054);
 label(28,446,730,0,a,*notice?notice:"Cima / baixo Selecionar    ← → Alterar    B Voltar");
}
static void videoAction(int k){
 if(k==3||k==6){videoStudio=0;notice="";return;}
 if(k==29||k==32){videoRow^=1;return;}
 if(k!=30&&k!=31&&k!=1&&k!=2&&k!=5)return;
 int a=videoAspect,b=videoBezel,delta=(k==30||k==2)?-1:1;
 if(videoRow==0){videoAspect=(videoAspect+7+delta)%7;if(videoAspect<2||videoAspect>4)videoBezel=0;}
 else {videoBezel=(videoBezel+4+delta)%4;if(videoBezel&&(videoAspect<2||videoAspect>4))videoAspect=2;}
 if(!saveVideo()){videoAspect=a;videoBezel=b;notice="Erro ao salvar perfil";}
 else notice="Perfil salvo";
}
