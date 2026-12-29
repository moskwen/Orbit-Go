// Control Studio shares the existing per-game profile with the SD launcher.
static void studioView(Game*g,int a){
 const char*items[]={"Controle","Girar tela","Flippers Y / 0","Mídia local","Capa online","Retomada","Mouse","Passo do menu","Inverter X / Y","Restaurar perfil"};
 const char*mouse[]={"Auto","0","1","2"};
 const char*axis[]={"Não","X","Y","X + Y"};
 const char*values[]={profiles[g->control],turns[g->rotate],flips[g->flip],"Buscar","Buscar",eligible(g)?yesno(g->resume):"Indisp.",mouse[g->mouse],speedNames[speed],axis[invertX+2*invertY],"X + A"};
 box(16,14,768,440,bg);box(16,14,768,4,a);
 label(34,44,220,1,a,"CONTROL STUDIO");label(271,44,485,1,white,g->name);
 box(30,75,265,294,panel);
 label(48,97,230,0,muted,"GAMESTATION GO");
 // Screen, D-pad, face buttons, numeric pad and analog controls.
 box(42,135,240,121,0x354961);box(95,146,132,80,bg);
 label(106,185,115,0,a,profiles[g->control]);
 box(53,175,30,10,white);box(63,165,10,30,white);
 box(53,213,30,20,g->control==1||g->control==2?a:bg);
 for(int j=0;j<4;j++){
  int x=240+(j==0?16:j==1?-16:0),y=175+(j==2?16:j==3?-16:0);
  box(x,y,14,14,j==1&&g->flip?a:white);
 }
 for(int j=0;j<12;j++)box(118+j%3*13,232+j/3*5,10,4,j==10&&g->flip?a:muted);
 box(237,214,23,22,g->control==3?a:bg);
 label(48,289,229,0,a,g->flip?"Y + 0    /    FLIPPERS":"PERFIL POR JOGO");
 label(48,320,225,0,white,names[g->system]);
 for(int i=0;i<10;i++){
  int y=88+i*32,fg=i==choice?bg:white;
  if(i==choice)box(307,y-14,455,29,a);
  label(320,y,268,0,fg,items[i]);label(615,y,144,0,i==choice?bg:a,values[i]);
 }
 const char*help=choice==0?"← Ficha    → Mídia    Y Opções da lista    A Alterar":choice==3?"A Este jogo    X Console    Y Vídeos    B Cancelar":choice==4?"A Este jogo    X Até 20 a partir daqui    B Cancelar":choice==5?"Salva ao sair do RetroArch. Use apenas em cores compatíveis.":choice==9?"X depois A restaura controles. Os arquivos de estado ficam no cartão.":choice>=7?"Ajuste global da navegação no menu. B volta.":"← Ficha    → Mídia    A Alterar    B Voltar";
 label(34,421,733,0,a,*notice?notice:help);
}
static int confirmReset;
static void studioEdit(Game*g,int k){
 if(choice==9&&k==0){confirmReset=1;notice="Pressione A para confirmar a restauração";return;}
 if(k==1){
  if(choice==5){if(eligible(g))g->resume=!g->resume;else notice="Retomada indisponível para este sistema";}
  if(choice==6)g->mouse=(g->mouse+1)%4;
  if(choice==7)speed=(speed+1)%3;
  if(choice==8){int v=(invertX+2*invertY+1)%4;invertX=v&1;invertY=v>>1;}
  if(choice==7||choice==8)saveTuning();
  if(choice==9&&confirmReset){g->control=g->rotate=g->flip=g->mouse=g->resume=0;notice="Perfil restaurado";}
  if(!save(4))notice="Erro ao salvar perfil";
 }
 confirmReset=0;
}
