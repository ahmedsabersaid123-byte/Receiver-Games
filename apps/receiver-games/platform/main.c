#include "../core/game.h"
#include "rg_fb.h"
#include "rg_input.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define BG 0x101820
#define PANEL 0x203040
#define WHITE 0xf2f4f8
#define GREEN 0x39d98a
#define YELLOW 0xffd166
#define RED 0xff6868

static const char *action_names[RG_ACTIONS]={"UP","DOWN","LEFT","RIGHT","OK"};
static void center_text(RG_Framebuffer *fb,int y,const char *s,int scale,uint32_t c){int w=(int)strlen(s)*6*scale;rg_fb_text(fb,(fb->width-w)/2,y,s,scale,c);}
static void title(RG_Framebuffer *fb,const char *sub){rg_fb_clear(fb,BG);center_text(fb,24,"RECEIVER GAMES",3,GREEN);center_text(fb,65,sub,1,WHITE);}
static void draw_menu(RG_Framebuffer *fb,int sel,int inputs){
 const char *items[]={"PLAY SNAKE","CALIBRATE REMOTE","INPUT TEST","EXIT"};
 title(fb,"FIRST PLAYABLE BUILD");
 char status[48];snprintf(status,sizeof(status),"INPUT DEVICES %d",inputs);center_text(fb,105,status,1,YELLOW);
 for(int i=0;i<4;i++){int y=150+i*55;rg_fb_rect(fb,fb->width/2-150,y,300,38,i==sel?GREEN:PANEL);center_text(fb,y+12,items[i],1,i==sel?BG:WHITE);}
 center_text(fb,fb->height-30,"ARROWS MOVE   OK SELECT",1,WHITE);
}
static void draw_snake(RG_Framebuffer *fb,const RG_Snake *g){
 title(fb,"SNAKE");char score[40];snprintf(score,sizeof(score),"SCORE %u",g->score);center_text(fb,96,score,2,YELLOW);
 int cell=18,ox=(fb->width-RG_BOARD_WIDTH*cell)/2,oy=130;
 rg_fb_rect(fb,ox-3,oy-3,RG_BOARD_WIDTH*cell+6,RG_BOARD_HEIGHT*cell+6,WHITE);
 rg_fb_rect(fb,ox,oy,RG_BOARD_WIDTH*cell,RG_BOARD_HEIGHT*cell,PANEL);
 rg_fb_rect(fb,ox+g->food.x*cell+4,oy+g->food.y*cell+4,cell-8,cell-8,RED);
 for(int i=0;i<g->length;i++)rg_fb_rect(fb,ox+g->body[i].x*cell+2,oy+g->body[i].y*cell+2,cell-4,cell-4,i?GREEN:YELLOW);
 center_text(fb,fb->height-28,g->game_over?(g->won?"YOU WIN - OK MENU":"GAME OVER - OK MENU"):"BACK TO MENU",1,WHITE);
}
static void draw_calibration(RG_Framebuffer *fb,int action,int phase,unsigned short first){
 title(fb,"REMOTE CALIBRATION");
 char msg[64];snprintf(msg,sizeof(msg),"ACTION %s",action_names[action]);center_text(fb,125,msg,2,YELLOW);
 center_text(fb,175,phase==0?"PRESS THE REMOTE BUTTON": "PRESS SAME BUTTON AGAIN",1,WHITE);
 if(phase){snprintf(msg,sizeof(msg),"CAPTURED CODE %u",first);center_text(fb,210,msg,1,GREEN);}
 center_text(fb,fb->height-35,"ONE BUTTON AT A TIME",1,WHITE);
}
int main(void){
 const char *fbpath=getenv("RG_FB");RG_Framebuffer fb;
 if(rg_fb_open(&fb,fbpath)<0){fprintf(stderr,"Cannot open framebuffer. Set RG_FB or check /dev/fb0.\n");return 2;}
 RG_Input in;int n=rg_input_open(&in);if(n<0)n=0;
 const char *cfg=getenv("RG_CONFIG");if(!cfg)cfg="/home/gx/receiver-games-controls.cfg";
 int screen=0,selected=0,running=1,tick=0,cal_action=0,cal_phase=0;unsigned short first_code=0;
 RG_Snake game;draw_menu(&fb,selected,n);
 while(running){
  unsigned short code=0;
  if(rg_input_next(&in,screen==1?120:100,&code)){
   int a=rg_input_action(&in,code);
   if(a<0){if(code==KEY_UP)a=RG_UP;else if(code==KEY_DOWN)a=RG_DOWN;else if(code==KEY_LEFT)a=RG_LEFT;else if(code==KEY_RIGHT)a=RG_RIGHT;else if(code==KEY_ENTER||code==KEY_OK)a=RG_OK;}
   if(screen==0){
    if(a==RG_UP)selected=(selected+3)%4;else if(a==RG_DOWN)selected=(selected+1)%4;
    else if(a==RG_OK){if(selected==0){rg_snake_init(&game,(uint32_t)time(NULL));screen=1;tick=0;}
     else if(selected==1){screen=3;cal_action=0;cal_phase=0;first_code=0;}
     else if(selected==2)screen=2;else running=0;}
   }else if(screen==1){if(a==RG_UP)rg_snake_set_direction(&game,RG_DIR_UP);else if(a==RG_DOWN)rg_snake_set_direction(&game,RG_DIR_DOWN);else if(a==RG_LEFT)rg_snake_set_direction(&game,RG_DIR_LEFT);else if(a==RG_RIGHT)rg_snake_set_direction(&game,RG_DIR_RIGHT);else if(a==RG_OK&&game.game_over)screen=0;}
   else if(screen==2){if(a==RG_OK||code==KEY_ESC)screen=0;}
   else if(screen==3){
    if(cal_phase==0){first_code=code;cal_phase=1;}
    else if(code==first_code){in.codes[cal_action]=code;cal_action++;cal_phase=0;first_code=0;if(cal_action>=RG_ACTIONS){if(rg_input_save(&in,cfg)==0)screen=4;else screen=5;}}
    else {first_code=0;cal_phase=0;}
   }else if(screen==4||screen==5)screen=0;
  }
  if(screen==0)draw_menu(&fb,selected,n);
  else if(screen==1){if(++tick>=3){rg_snake_step(&game);tick=0;}draw_snake(&fb,&game);}
  else if(screen==2){title(&fb,"INPUT TEST");center_text(&fb,130,"PRESS ANY REMOTE BUTTON",1,YELLOW);if(code){char msg[40];snprintf(msg,sizeof(msg),"LINUX KEY CODE %u",code);center_text(&fb,170,msg,2,GREEN);}center_text(&fb,fb.height-30,"OK OR BACK TO RETURN",1,WHITE);}
  else if(screen==3)draw_calibration(&fb,cal_action<RG_ACTIONS?cal_action:RG_ACTIONS-1,cal_phase,first_code);
  else if(screen==4||screen==5){title(&fb,screen==4?"CALIBRATION SAVED":"SAVE FAILED");center_text(&fb,150,"PRESS OK TO RETURN",1,WHITE);}
 }
 rg_input_close(&in);rg_fb_close(&fb);return 0;
}
