// Build an ordered index once per sort change, never once per frame.
static int compact,sorting,quick,quickRow,order[MAX],first[256],stars[256];
static const char*orders[]={"Do cartão","A até Z","Z até A","Favoritos"};
static int byTitle(const void*a,const void*b){
 int i=*(const int*)a,j=*(const int*)b;
 int c=sorting==3?games[j].fav-games[i].fav:0;
 if(!c)c=sorting==2?strcasecmp(games[j].name,games[i].name):strcasecmp(games[i].name,games[j].name);
 return c?c:i-j;
}
static void orderGames(void){
 for(int i=0;i<total;i++)order[i]=i;
 if(sorting)qsort(order,total,sizeof(int),byTitle);
}
static void initBrowse(void){
 FILE*f=fopen("browse.cfg","r");
 if(f){
  if(fscanf(f,"%d%d",&compact,&sorting)!=2||compact<0||compact>1||sorting<0||sorting>3)compact=sorting=0;
  fclose(f);
 }
 for(int i=total-1;i>=0;i--){int s=games[i].system;first[s]=i;
  if(pinMember[i]&&s!=pinSystem){first[pinSystem]=i;stars[pinSystem]+=games[i].fav;}
  if(portMember[i]&&s!=portsSystem){first[portsSystem]=i;stars[portsSystem]+=games[i].fav;}
  stars[s]+=games[i].fav;if(fbMember[i]&&s!=fbSystem){first[fbSystem]=i;stars[fbSystem]+=games[i].fav;}}
 for(int i=nrecent-1;i>=0;i--){int id=recent[i];first[games[id].system]=id;if(pinMember[id])first[pinSystem]=id;if(portMember[id])first[portsSystem]=id;if(fbMember[id])first[fbSystem]=id;}
 orderGames();
}
static int storeBrowse(void){
 FILE*f=fopen("browse.tmp","w");if(!f)return 0;
 int ok=fprintf(f,"%d %d\n",compact,sorting)>0;
 return !fclose(f)&&ok&&!rename("browse.tmp","browse.cfg");
}
