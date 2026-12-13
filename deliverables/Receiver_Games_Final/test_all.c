/* Host-side logic tests. These prove game/launcher/IR-learning LOGIC only; nothing about the receiver. */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "../launcher/launcher.h"
static int fails=0,total=0;
#define CHECK(c) do{ total++; if(!(c)){ fails++; printf("FAIL %s:%d  %s\n",__FILE__,__LINE__,#c);} }while(0)
static uint32_t fb[SCR_W*SCR_H]; static uint32_t now_ms; static int presents;
static void fr(int x,int y,int w,int h,uint32_t c){ for(int j=y;j<y+h;j++)for(int i=x;i<x+w;i++) if(i>=0&&j>=0&&i<SCR_W&&j<SCR_H) fb[j*SCR_W+i]=c; }
static void tx(int x,int y,const char*s,int sc,uint32_t c){ for(int i=0;s[i];i++) if(s[i]!=' ') fr(x+i*6*sc,y,5*sc,7*sc,c); }
static void pr(void){ presents++; }
static key_t_ pk(void){ return K_NONE; } static uint32_t ms(void){ return now_ms; } static void sl(uint32_t m){ (void)m; }
static const hal_t H={fr,tx,pr,pk,ms,sl}; const hal_t*HAL=&H;

static void test_snake(void){
  snake_t s={0}; snake_init(&s,123);
  CHECK(s.len==3 && !s.over && s.score==0);
  snake_turn(&s,3); snake_step(&s); CHECK(s.x[0]==SN_W/2+1);   /* 180-degree reversal ignored */
  /* eat food */
  snake_init(&s,5); s.fx=s.x[0]+1; s.fy=s.y[0]; int l=s.len; snake_step(&s);
  CHECK(s.len==l+1 && s.score==10);
  /* wall collision */
  snake_init(&s,5); for(int i=0;i<100&&!s.over;i++) snake_step(&s); CHECK(s.over);
  /* best score survives restart */
  s.best=777; snake_init(&s,9); CHECK(s.best==777);
  /* self collision: coil */
  snake_init(&s,5); s.len=5; int xs[5]={5,5,6,6,6},ys[5]={5,6,6,5,4}; for(int i=0;i<5;i++){s.x[i]=xs[i];s.y[i]=ys[i];}
  s.dir=s.next_dir=0; s.fx=0;s.fy=0; snake_turn(&s,3); snake_step(&s); /* head 5,5 -> 4,5 ok */ CHECK(!s.over);
  /* turn down into body */
  snake_init(&s,5); s.len=6; int x2[6]={5,6,6,5,4,4},y2[6]={5,5,6,6,6,5}; for(int i=0;i<6;i++){s.x[i]=x2[i];s.y[i]=y2[i];}
  s.dir=s.next_dir=3; s.fx=20;s.fy=10; snake_turn(&s,2); snake_step(&s); CHECK(s.over);
}
static void test_tetris(void){
  tetris_t t={0}; tetris_init(&t,42);
  CHECK(!t.over && t.level==1);
  for(int p=0;p<7;p++){ int n=0; for(int y=0;y<4;y++)for(int x=0;x<4;x++) n+=tetris_bit(p,0,x,y); CHECK(n==4);
    for(int r=1;r<4;r++){ n=0; for(int y=0;y<4;y++)for(int x=0;x<4;x++) n+=tetris_bit(p,r,x,y); CHECK(n==4);} }
  int x0=t.px; CHECK(tetris_move(&t,-1)&&t.px==x0-1);
  for(int i=0;i<20;i++) tetris_move(&t,-1); CHECK(t.px>=-1);          /* wall stops it */
  /* line clear: fill bottom row except 4 cells with O-piece layout */
  tetris_init(&t,1); memset(t.board,0,sizeof t.board);
  for(int x=0;x<TT_W;x++) t.board[TT_H-1][x]=1; t.board[TT_H-1][4]=0; t.board[TT_H-1][5]=0;
  t.piece=1; t.rot=0; t.px=3; t.py=0;   /* O piece occupies x=4..5 in 4x4 col 1..2 -> px+1 */
  int sc=t.score; tetris_hard_drop(&t); CHECK(t.lines>=1 && t.score>sc);
  /* level up after 10 lines */
  tetris_init(&t,1); t.lines=9; memset(t.board,0,sizeof t.board);
  for(int x=0;x<TT_W;x++) t.board[TT_H-1][x]=(x==4||x==5)?0:1;
  t.piece=1; t.rot=0; t.px=3; t.py=0; tetris_hard_drop(&t); CHECK(t.level==2);
  CHECK(tetris_gravity_ms(&t)<800);
  /* game over when stack reaches spawn */
  tetris_init(&t,3); for(int i=0;i<200&&!t.over;i++) tetris_hard_drop(&t); CHECK(t.over);
  CHECK(!tetris_move(&t,1) && !tetris_rotate(&t));
  int b=t.best; tetris_init(&t,3); CHECK(t.best==b && !t.over);
  /* rotation at wall uses kick and never overlaps */
  tetris_init(&t,7); t.piece=0; t.rot=1; t.px=-1; t.py=5; CHECK(tetris_rotate(&t)); CHECK(t.px>=-2 && t.px<TT_W);
}
static void test_ir(void){
  irmap_t m; irmap_begin(&m); uint32_t codes[6]={0x1001,0x1002,0x1003,0x1004,0x1005,0x1006}; int done=0;
  CHECK(!irmap_feed(&m,0xAA)); CHECK(!irmap_feed(&m,0xBB)); CHECK(m.error==1 && m.step==1);   /* mismatch restarts */
  for(int k=0;k<6;k++){ irmap_feed(&m,codes[k]); done=irmap_feed(&m,codes[k]); }
  CHECK(done && m.step==K_COUNT);
  for(int k=0;k<6;k++) CHECK(irmap_lookup(&m,codes[k])==(key_t_)(k+1));
  CHECK(irmap_lookup(&m,0xDEAD)==K_NONE);
  uint8_t buf[64]; int n=irmap_serialize(&m,buf,sizeof buf); CHECK(n>0);
  irmap_t m2; CHECK(irmap_load(&m2,buf,n)==0); CHECK(irmap_lookup(&m2,codes[4])==K_OK);
  buf[8]^=1; CHECK(irmap_load(&m2,buf,n)==-1);                  /* corruption detected */
  irmap_t p; irmap_begin(&p); CHECK(irmap_serialize(&p,buf,sizeof buf)==-1);   /* incomplete map refused */
  /* duplicate button rejected */
  irmap_begin(&p); irmap_feed(&p,7); irmap_feed(&p,7); irmap_feed(&p,7); irmap_feed(&p,7); CHECK(p.error==2 && p.step==2);
}
static void test_launcher(void){
  launcher_t L; launcher_init(&L,99,NULL); CHECK(L.st==S_LEARN);
  uint32_t c[6]={0x11,0x12,0x13,0x14,0x15,0x16}; for(int k=0;k<6;k++){ launcher_on_raw(&L,c[k],0); launcher_on_raw(&L,c[k],0); }
  CHECK(L.st==S_MENU);
  launcher_draw(&L); CHECK(presents>0);
  launcher_on_raw(&L,c[4],0); CHECK(L.st==S_SNAKE_START);             /* OK on item 0 */
  launcher_on_raw(&L,c[5],0); CHECK(L.st==S_MENU);                     /* BACK */
  launcher_on_raw(&L,c[1],0); CHECK(L.sel==1); launcher_on_raw(&L,c[4],0); CHECK(L.st==S_TETRIS_START);
  launcher_on_raw(&L,c[4],0); CHECK(L.st==S_TETRIS); launcher_on_raw(&L,c[3],0); launcher_on_raw(&L,c[0],0); launcher_draw(&L);
  launcher_on_raw(&L,c[5],0); CHECK(L.st==S_MENU);
  launcher_on_raw(&L,c[0],0); launcher_on_raw(&L,c[4],0); launcher_on_raw(&L,c[4],0); CHECK(L.st==S_SNAKE);
  launcher_on_raw(&L,0x9999,0); CHECK(L.st==S_SNAKE);                  /* unknown code ignored */
  uint32_t t=0; for(int i=0;i<400&&L.st==S_SNAKE;i++){ t+=200; launcher_tick(&L,t); } CHECK(L.st==S_SNAKE_OVER);
  launcher_draw(&L); launcher_on_raw(&L,c[4],t); CHECK(L.st==S_SNAKE);   /* retry */
  launcher_on_raw(&L,c[5],t); CHECK(L.st==S_MENU);
  /* skips learning when a saved map exists */
  irmap_t saved=L.ir; launcher_t L2; launcher_init(&L2,1,&saved); CHECK(L2.st==S_MENU);
  /* full-frame render of every state must not crash */
  for(int s=0;s<=S_TETRIS_OVER;s++){ L2.st=(lstate_t)s; launcher_draw(&L2); }
  /* dump menu frame as PPM for visual check */
  L2.st=S_MENU; launcher_draw(&L2); FILE*f=fopen("/tmp/menu.ppm","wb"); fprintf(f,"P6\n%d %d\n255\n",SCR_W,SCR_H);
  for(int i=0;i<SCR_W*SCR_H;i++){ fputc(fb[i]>>16,f); fputc(fb[i]>>8,f); fputc(fb[i],f);} fclose(f);
}
/* fuzz: random key sequences must never crash and invariants must hold */
static void test_fuzz(void){
  launcher_t L; irmap_t m; irmap_begin(&m); uint32_t c[6]={1,2,3,4,5,6};
  for(int k=0;k<6;k++){ irmap_feed(&m,c[k]); irmap_feed(&m,c[k]); }
  launcher_init(&L,1,&m); uint32_t r=12345,t=0;
  for(int i=0;i<200000;i++){ r^=r<<13;r^=r>>17;r^=r<<5; t+=r%90; launcher_on_raw(&L,1+(r>>8)%7,t); launcher_tick(&L,t);
    if(L.st==S_SNAKE){ CHECK(L.sn.len>=3&&L.sn.len<=SN_MAX); CHECK((L.sn.x[0]>=0&&L.sn.x[0]<SN_W&&L.sn.y[0]>=0&&L.sn.y[0]<SN_H)||L.sn.over); }
    if(L.st==S_TETRIS){ CHECK(L.tt.level>=1); } }
}
int main(void){ test_snake(); test_tetris(); test_ir(); test_launcher(); test_fuzz();
  printf("%d checks, %d failed\n",total,fails); return fails?1:0; }
