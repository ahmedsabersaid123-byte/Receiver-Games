#include "snake.h"
#include "../../source/common/rng.h"
static void place_food(snake_t*s){
  for(int t=0;t<10000;t++){
    int x=rng_next(&s->rng)%SN_W, y=rng_next(&s->rng)%SN_H, ok=1;
    for(int i=0;i<s->len;i++) if(s->x[i]==x&&s->y[i]==y){ok=0;break;}
    if(ok){s->fx=x;s->fy=y;return;}
  }
  s->over=1; /* board full */
}
void snake_init(snake_t*s, uint32_t seed){
  int best=s->best; *s=(snake_t){0}; s->best=best;
  s->rng=seed?seed:2463534242u; s->len=3; s->dir=s->next_dir=1;
  for(int i=0;i<3;i++){ s->x[i]=SN_W/2-i; s->y[i]=SN_H/2; }
  place_food(s);
}
void snake_turn(snake_t*s,int d){ if((d^s->dir)&1) s->next_dir=d; } /* no 180-degree reversal */
void snake_step(snake_t*s){
  if(s->over) return;
  s->dir=s->next_dir;
  int nx=s->x[0]+(s->dir==1)-(s->dir==3), ny=s->y[0]+(s->dir==2)-(s->dir==0);
  if(nx<0||ny<0||nx>=SN_W||ny>=SN_H){ s->over=1; goto fin; }
  int grow=(nx==s->fx&&ny==s->fy);
  int chk=s->len-(grow?0:1);
  for(int i=0;i<chk;i++) if(s->x[i]==nx&&s->y[i]==ny){ s->over=1; goto fin; }
  if(grow && s->len<SN_MAX) s->len++;
  for(int i=s->len-1;i>0;i--){ s->x[i]=s->x[i-1]; s->y[i]=s->y[i-1]; }
  s->x[0]=nx; s->y[0]=ny;
  if(grow){ s->score+=10; place_food(s); }
fin:
  if(s->score>s->best) s->best=s->score;
}
