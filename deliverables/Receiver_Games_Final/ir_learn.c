#include "ir_learn.h"
#include <string.h>
static const char* N[K_COUNT]={"-","UP","DOWN","LEFT","RIGHT","OK","BACK"};
const char* irmap_key_name(int k){ return (k>=0&&k<K_COUNT)?N[k]:"?"; }
void irmap_begin(irmap_t*m){ memset(m,0,sizeof *m); m->step=1; }
int irmap_feed(irmap_t*m,uint32_t raw){
  if(m->step>=K_COUNT) return 1;
  m->error=0;
  if(m->phase==0){ m->first=raw; m->phase=1; return 0; }
  if(raw!=m->first){ m->phase=0; m->error=1; return 0; }          /* mismatch: restart this key */
  for(int k=1;k<m->step;k++) if(m->known[k]&&m->code[k]==raw){     /* same button already used */
    m->phase=0; m->error=2; return 0; }
  m->code[m->step]=raw; m->known[m->step]=1; m->step++; m->phase=0;
  return m->step>=K_COUNT;
}
key_t_ irmap_lookup(const irmap_t*m,uint32_t raw){
  for(int k=1;k<K_COUNT;k++) if(m->known[k]&&m->code[k]==raw) return (key_t_)k;
  return K_NONE;
}
/* format: "RGIR" ver=1 count=6 then 6 x u32 LE, then xor8 checksum */
int irmap_serialize(const irmap_t*m,uint8_t*o,int cap){
  int n=4+1+1+4*(K_COUNT-1)+1; if(cap<n||m->step<K_COUNT) return -1;
  memcpy(o,"RGIR",4); o[4]=1; o[5]=K_COUNT-1; int p=6;
  for(int k=1;k<K_COUNT;k++){ uint32_t c=m->code[k]; for(int b=0;b<4;b++) o[p++]=(c>>(8*b))&255; }
  uint8_t x=0; for(int i=0;i<p;i++) x^=o[i]; o[p++]=x; return p;
}
int irmap_load(irmap_t*m,const uint8_t*in,int n){
  int need=4+1+1+4*(K_COUNT-1)+1; if(n!=need||memcmp(in,"RGIR",4)||in[4]!=1||in[5]!=K_COUNT-1) return -1;
  uint8_t x=0; for(int i=0;i<n-1;i++) x^=in[i]; if(x!=in[n-1]) return -1;
  irmap_begin(m); int p=6;
  for(int k=1;k<K_COUNT;k++){ uint32_t c=0; for(int b=0;b<4;b++) c|=(uint32_t)in[p++]<<(8*b); m->code[k]=c; m->known[k]=1; }
  m->step=K_COUNT; return 0;
}
