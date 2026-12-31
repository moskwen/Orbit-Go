static void wheel(int a){
 char line[88];int radius=count>=5?2:count>=3?1:0;
 for(int offset=-radius;offset<=radius;offset++){
  if(!offset)continue;
  int id=(pos+offset+count)%count;
  int near=abs(offset)==1;
  int x=near?53:71,y=269+offset*55+(offset>0?9:-9);
  int fg=near?muted:blend(bg,muted,.68f);
  label(x,y,259,near,fg,names[id]);
  snprintf(line,sizeof line,"%d",sizes[id]);label(328,y,68,0,fg,line);
 }
 if(count==2)label(54,338,323,1,muted,names[1-pos]);
 box(26,229,382,80,a);box(26,230,5,78,white);
 box(44,254,44,28,bg);box(48,250,36,4,bg);box(48,282,10,5,bg);box(74,282,10,5,bg);
 box(50,265,12,4,a);box(54,261,4,12,a);
 box(70,268,5,5,a);box(77,261,5,5,a);
 label(101,254,297,strlen(names[pos])>18?1:2,bg,names[pos]);
 snprintf(line,sizeof line,"%d jogos    /    %d favoritos",sizes[pos],stars[pos]);
 label(102,286,297,0,bg,line);
 int width=300/count;if(width<4)width=4;
 box(68,398,300,2,blend(bg,a,.28f));
 box(68+(count>1?(300-width)*pos/(count-1):0),397,width,4,a);
}
static void quickView(int a){
 const char*items[]={"Ficha do jogo","Surpreenda-me","Ordenar","Media Center","Control Studio","Testar controles","Aparência"};
 box(25,124,391,291,bg);box(25,124,391,3,a);
 label(41,151,338,0,a,"OPÇÕES DA LISTA");
 for(int i=0;i<7;i++){
  int y=176+i*33,fg=i==quickRow?bg:white;
  if(i==quickRow)box(33,y-15,372,30,a);
  label(46,y,332,1,fg,items[i]);
  if(i==2)label(228,y,174,0,tab==2?fg:i==quickRow?bg:a,tab==2?"Recentes":orders[sorting]);
 }
 label(40,399,366,0,muted,*notice?notice:"A Escolher    B Voltar");
}
static void quickAction(int k){
 notice="";
 if(k==3||k==13||k==6){quick=0;return;}
 if(k==29||k==32){quickRow=(quickRow+(k==29?6:1))%7;return;}
 if(quickRow==2&&(k==1||k==30||k==31||k==2||k==5)){
  if(tab==2){notice="Ordem fixa por último uso";return;}
  int prev=sorting;sorting=(sorting+(k==30||k==2?3:1))%4;
  if(!storeBrowse()){sorting=prev;notice="Erro ao salvar ordem";return;}
  orderGames();pos=top=0;rebuild();return;
 }
 if(k!=1)return;
 quick=0;
 if(quickRow==1){
  if(count>1)pos=(pos+1+rand()%(count-1))%count;
  rebuild();return;
 }
 if(quickRow==5){diagnostic=1;return;}
 if(quickRow==6){styling=1;styleRow=0;previousSkin=skin;preset=0;memcpy(previous,style,sizeof style);return;}
 if(quickRow==4){popup=1;choice=0;return;}
 page=quickRow==0?4:5;cursor=0;readInfo(&games[rows[pos]]);
 if(page==4&&!testing&&!details[0][0]&&!details[1][0]&&!details[3][0])fetch(&games[rows[pos]],"info");
}
