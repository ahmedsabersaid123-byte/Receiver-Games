#include "launcher.h"
#include <stdio.h>
void launcher_init(launcher_t*L,uint32_t seed,const irmap_t*saved){
  *L=(launcher_t){0}; L->seed=seed?seed:1;
  if(saved){ L->ir=*saved; L->have_map=1; L->st=S_MENU; } else { irmap_begin(&L->ir); L->st=S_LEARN; }
}
void launcher_init_menu(launcher_t*L,uint32_t seed){
  *L=(launcher_t){0}; L->seed=seed?seed:1; L->have_map=1; L->st=S_MENU;
}
static void start_snake(launcher_t*L,uint32_t now){ snake_init(&L->sn,L->seed++); L->st=S_SNAKE; L->last_tick=now; }
static void start_tetris(launcher_t*L,uint32_t now){ tetris_init(&L->tt,L->seed++); L->st=S_TETRIS; L->last_tick=now; }
void launcher_on_raw(launcher_t*L,uint32_t raw,uint32_t now){
  if(L->st==S_LEARN){ if(irmap_feed(&L->ir,raw)){ L->have_map=1; L->st=S_MENU; } return; }
  launcher_on_key(L,irmap_lookup(&L->ir,raw),now);
}
void launcher_on_key(launcher_t*L,key_t_ k,uint32_t now){
  if(k==K_NONE) return;
  switch(L->st){
  case S_LEARN: break;
  case S_MENU:
    if(k==K_BACK){ L->st=S_EXIT; break; }
    if(k==K_UP||k==K_LEFT) L->sel=(L->sel+1)%2;
    else if(k==K_DOWN||k==K_RIGHT) L->sel=(L->sel+1)%2;
    else if(k==K_OK) L->st=L->sel?S_TETRIS_START:S_SNAKE_START;
    break;
  case S_SNAKE_START: if(k==K_OK) start_snake(L,now); else if(k==K_BACK) L->st=S_MENU; break;
  case S_TETRIS_START: if(k==K_OK) start_tetris(L,now); else if(k==K_BACK) L->st=S_MENU; break;
  case S_SNAKE:
    if(k==K_BACK){ L->st=S_MENU; break; }
    if(k==K_UP) snake_turn(&L->sn,0); else if(k==K_RIGHT) snake_turn(&L->sn,1);
    else if(k==K_DOWN) snake_turn(&L->sn,2); else if(k==K_LEFT) snake_turn(&L->sn,3);
    break;
  case S_TETRIS:
    if(k==K_BACK){ L->st=S_MENU; break; }
    if(k==K_LEFT) tetris_move(&L->tt,-1); else if(k==K_RIGHT) tetris_move(&L->tt,1);
    else if(k==K_UP) tetris_rotate(&L->tt); else if(k==K_DOWN) tetris_soft_drop(&L->tt);
    else if(k==K_OK) tetris_hard_drop(&L->tt);
    if(L->tt.over) L->st=S_TETRIS_OVER;
    break;
  case S_SNAKE_OVER: if(k==K_OK) start_snake(L,now); else if(k==K_BACK) L->st=S_MENU; break;
  case S_TETRIS_OVER: if(k==K_OK) start_tetris(L,now); else if(k==K_BACK) L->st=S_MENU; break;
  case S_EXIT: break;
  }
}
void launcher_tick(launcher_t*L,uint32_t now){
  if(L->st==S_SNAKE){
    int ms=150-(L->sn.score/50)*10; if(ms<70) ms=70;
    if(now-L->last_tick>=(uint32_t)ms){ L->last_tick=now; snake_step(&L->sn); if(L->sn.over) L->st=S_SNAKE_OVER; }
  } else if(L->st==S_TETRIS){
    if(now-L->last_tick>=(uint32_t)tetris_gravity_ms(&L->tt)){ L->last_tick=now; tetris_soft_drop(&L->tt); if(L->tt.over) L->st=S_TETRIS_OVER; }
  }
}
#define BG 0xFF101820u
#define FG 0xFFFFFFFFu
static void T(int x,int y,const char*s,int sc,uint32_t c){ HAL->text(x,y,s,sc,c); }
void launcher_draw(const launcher_t*L){
  char b[64]; HAL->fill_rect(0,0,SCR_W,SCR_H,BG);
  switch(L->st){
  case S_LEARN:
    T(150,30,"REMOTE SETUP",4,FG);
    snprintf(b,sizeof b,"Press button for: %s",irmap_key_name(L->ir.step)); T(120,140,b,3,0xFFFFD040u);
    T(120,190,L->ir.phase?"Press AGAIN to confirm":"Press the button once",2,FG);
    if(L->ir.error==1) T(120,230,"Mismatch - try again",2,0xFFFF5050u);
    if(L->ir.error==2) T(120,230,"Button already used",2,0xFFFF5050u);
    break;
  case S_MENU:
    T(130,30,"RECEIVER GAMES",4,FG);
    HAL->fill_rect(120,120+L->sel*70,400,56,0xFF2060C0u);
    T(150,135,"1. SNAKE",3,FG); T(150,205,"2. TETRIS",3,FG);
    T(100,320,"UP/DOWN select  OK start  BACK exit",2,0xFFA0A0A0u); break;
  case S_SNAKE_START: T(190,100,"SNAKE",5,0xFF40E060u); T(150,220,"OK = start   BACK = menu",2,FG); break;
  case S_TETRIS_START: T(180,100,"TETRIS",5,0xFF40C0FFu); T(150,220,"OK = start   BACK = menu",2,FG); break;
  case S_SNAKE: {
    const snake_t*s=&L->sn; int c=18,ox=32,oy=20;
    HAL->fill_rect(ox-2,oy-2,SN_W*c+4,SN_H*c+4,0xFF404040u);
    HAL->fill_rect(ox,oy,SN_W*c,SN_H*c,0xFF000000u);
    HAL->fill_rect(ox+s->fx*c,oy+s->fy*c,c-1,c-1,0xFFFF4040u);
    for(int i=0;i<s->len;i++) HAL->fill_rect(ox+s->x[i]*c,oy+s->y[i]*c,c-1,c-1,i?0xFF40E060u:0xFFA0FFA0u);
    snprintf(b,sizeof b,"Score %d  Best %d",s->score,s->best); T(32,340,b,2,FG); break; }
  case S_SNAKE_OVER:
    T(150,80,"GAME OVER",5,0xFFFF5050u); snprintf(b,sizeof b,"Score %d  Best %d",L->sn.score,L->sn.best);
    T(160,170,b,3,FG); T(120,250,"OK = retry   BACK = menu",2,FG); break;
  case S_TETRIS: case S_TETRIS_OVER: {
    const tetris_t*t=&L->tt; int c=16,ox=200,oy=20;
    if(L->st==S_TETRIS_OVER){ T(150,80,"GAME OVER",5,0xFFFF5050u); snprintf(b,sizeof b,"Score %d  Best %d",t->score,t->best);
      T(160,170,b,3,FG); T(120,250,"OK = retry   BACK = menu",2,FG); break; }
    HAL->fill_rect(ox-2,oy-2,TT_W*c+4,TT_H*c+4,0xFF404040u); HAL->fill_rect(ox,oy,TT_W*c,TT_H*c,0xFF000000u);
    for(int y=0;y<TT_H;y++)for(int x=0;x<TT_W;x++) if(t->board[y][x]) HAL->fill_rect(ox+x*c,oy+y*c,c-1,c-1,0xFF3080E0u);
    for(int y=0;y<4;y++)for(int x=0;x<4;x++) if(tetris_bit(t->piece,t->rot,x,y)&&t->py+y>=0)
      HAL->fill_rect(ox+(t->px+x)*c,oy+(t->py+y)*c,c-1,c-1,0xFFFFC040u);
    snprintf(b,sizeof b,"Score %d",t->score); T(400,40,b,2,FG);
    snprintf(b,sizeof b,"Lines %d",t->lines); T(400,70,b,2,FG);
    snprintf(b,sizeof b,"Level %d",t->level); T(400,100,b,2,FG);
    T(400,140,"NEXT",2,FG);
    for(int y=0;y<4;y++)for(int x=0;x<4;x++) if(tetris_bit(t->next,0,x,y)) HAL->fill_rect(400+x*c,170+y*c,c-1,c-1,0xFF40E0A0u);
    break; }
  case S_EXIT: break;
  }
  HAL->present();
}
