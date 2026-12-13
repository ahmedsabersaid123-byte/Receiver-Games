#include "rg_input.h"
#include <dirent.h>
#include <fcntl.h>
#include <poll.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>

static const char *names[RG_ACTIONS]={"UP","DOWN","LEFT","RIGHT","OK"};
static void load_map(RG_Input *in,const char *path){
 for(int i=0;i<RG_ACTIONS;i++)in->codes[i]=0;
 FILE *f=fopen(path,"r");if(!f)return;char name[24];unsigned code;
 while(fscanf(f,"%23s %u",name,&code)==2)for(int i=0;i<RG_ACTIONS;i++)if(!strcmp(name,names[i]))in->codes[i]=(unsigned short)code;
 fclose(f);
}
int rg_input_open(RG_Input *in){
 memset(in,0,sizeof(*in));for(int i=0;i<16;i++)in->fd[i]=-1;
 const char *cfg=getenv("RG_CONFIG");load_map(in,cfg?cfg:"/home/gx/receiver-games-controls.cfg");
 DIR *d=opendir("/dev/input");if(!d)return -1;struct dirent *e;
 while((e=readdir(d))&&in->count<16){if(strncmp(e->d_name,"event",5))continue;char p[128];snprintf(p,sizeof(p),"/dev/input/%s",e->d_name);int fd=open(p,O_RDONLY|O_NONBLOCK);if(fd>=0)in->fd[in->count++]=fd;}
 closedir(d);return in->count;
}
void rg_input_close(RG_Input *in){for(int i=0;i<in->count;i++)if(in->fd[i]>=0)close(in->fd[i]);in->count=0;}
int rg_input_next(RG_Input *in,int timeout,unsigned short *code){
 struct pollfd p[16];for(int i=0;i<in->count;i++){p[i].fd=in->fd[i];p[i].events=POLLIN;p[i].revents=0;}
 if(!in->count){usleep((useconds_t)(timeout>0?timeout:10)*1000);return 0;}
 int n=poll(p,in->count,timeout);if(n<=0)return 0;
 for(int i=0;i<in->count;i++)if(p[i].revents&POLLIN){struct input_event ev;while(read(in->fd[i],&ev,sizeof(ev))==(ssize_t)sizeof(ev)){if(ev.type==EV_KEY&&ev.value!=0){*code=ev.code;return 1;}}}
 return 0;
}
int rg_input_action(const RG_Input *in,unsigned short c){for(int i=0;i<RG_ACTIONS;i++)if(in->codes[i]&&in->codes[i]==c)return i;return -1;}
int rg_input_calibrate(RG_Input *in,const char *path){
 FILE *f=fopen(path,"w");if(!f)return -1;
 for(int a=0;a<RG_ACTIONS;a++){printf("Press remote button for %s, then press it again to confirm.\n",names[a]);fflush(stdout);
  unsigned short first=0,second=0;while(!first)rg_input_next(in,250,&first);printf("Captured code %u. Confirm with same button.\n",first);fflush(stdout);
  while(!second)rg_input_next(in,250,&second);if(first!=second){printf("Mismatch; calibration cancelled.\n");fclose(f);unlink(path);return -1;}
  in->codes[a]=first;fprintf(f,"%s %u\n",names[a],first);
 }
 fclose(f);return 0;
}
