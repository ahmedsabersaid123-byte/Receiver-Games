#include "tetris.h"
#include "../../source/common/rng.h"
#include <string.h>
static const uint16_t SH[7]={0x0F00,0x6600,0x4E00,0x6C00,0xC600,0x8E00,0x2E00}; /* I O T S Z J L */
int tetris_bit(int piece,int rot,int x,int y){
  int xx=x,yy=y;
  for(int r=0;r<(rot&3);r++){ int nx=3-yy, ny=xx; xx=nx; yy=ny; }
  return (SH[piece]>>(15-(yy*4+xx)))&1;
}
static int fits(const tetris_t*t,int p,int r,int px,int py){
  for(int y=0;y<4;y++)for(int x=0;x<4;x++) if(tetris_bit(p,r,x,y)){
    int bx=px+x, by=py+y;
    if(bx<0||bx>=TT_W||by>=TT_H) return 0;
    if(by>=0 && t->board[by][bx]) return 0;
  }
  return 1;
}
static void spawn(tetris_t*t){
  t->piece=t->next; t->next=rng_next(&t->rng)%7; t->rot=0; t->px=3; t->py=-1;
  if(!fits(t,t->piece,0,t->px,t->py)){ t->over=1; if(t->score>t->best)t->best=t->score; }
}
void tetris_init(tetris_t*t,uint32_t seed){
  int best=t->best; memset(t,0,sizeof *t); t->best=best;
  t->rng=seed?seed:2463534242u; t->level=1; t->next=rng_next(&t->rng)%7; spawn(t);
}
int tetris_move(tetris_t*t,int dx){ if(t->over||!fits(t,t->piece,t->rot,t->px+dx,t->py)) return 0; t->px+=dx; return 1; }
int tetris_rotate(tetris_t*t){
  if(t->over) return 0;
  int nr=(t->rot+1)&3;
  static const int kick[5]={0,-1,1,-2,2};
  for(int k=0;k<5;k++) if(fits(t,t->piece,nr,t->px+kick[k],t->py)){ t->rot=nr; t->px+=kick[k]; return 1; }
  return 0;
}
static void lock_piece(tetris_t*t){
  for(int y=0;y<4;y++)for(int x=0;x<4;x++) if(tetris_bit(t->piece,t->rot,x,y)){
    int by=t->py+y,bx=t->px+x; if(by>=0&&by<TT_H) t->board[by][bx]=t->piece+1;
  }
  int cleared=0;
  for(int y=TT_H-1;y>=0;){
    int full=1; for(int x=0;x<TT_W;x++) if(!t->board[y][x]){full=0;break;}
    if(full){ memmove(&t->board[1],&t->board[0],y*TT_W); memset(t->board[0],0,TT_W); cleared++; }
    else y--;
  }
  static const int pts[5]={0,100,300,500,800};
  t->score+=pts[cleared]*t->level; t->lines+=cleared;
  t->level=1+t->lines/10; if(t->score>t->best)t->best=t->score;
  spawn(t);
}
int tetris_soft_drop(tetris_t*t){
  if(t->over) return 0;
  if(fits(t,t->piece,t->rot,t->px,t->py+1)){ t->py++; return 1; }
  lock_piece(t); return 0;
}
void tetris_hard_drop(tetris_t*t){
  if(t->over) return;
  int d=0;
  while(fits(t,t->piece,t->rot,t->px,t->py+1)){t->py++;d++;}
  t->score+=2*d; lock_piece(t);
}
int tetris_gravity_ms(const tetris_t*t){ int g=800-(t->level-1)*70; return g<80?80:g; }
