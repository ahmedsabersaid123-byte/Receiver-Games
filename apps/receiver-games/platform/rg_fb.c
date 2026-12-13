#include "rg_fb.h"
#include <linux/fb.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

static const uint8_t font[38][7] = {
{14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,2,4,8,31},{30,1,1,14,1,1,30},
{2,6,10,18,31,2,2},{31,16,16,30,1,1,30},{6,8,16,30,17,17,14},{31,1,2,4,8,8,8},
{14,17,17,14,17,17,14},{14,17,17,15,1,2,12},
{14,17,17,31,17,17,17},{30,17,17,30,17,17,30},{14,17,16,16,16,17,14},
{30,17,17,17,17,17,30},{31,16,16,30,16,16,31},{31,16,16,30,16,16,16},
{14,17,16,23,17,17,15},{17,17,17,31,17,17,17},{14,4,4,4,4,4,14},
{7,2,2,2,18,18,12},{17,18,20,24,20,18,17},{16,16,16,16,16,16,31},
{17,27,21,21,17,17,17},{17,25,21,19,17,17,17},{14,17,17,17,17,17,14},
{30,17,17,30,16,16,16},{14,17,17,17,21,18,13},{30,17,17,30,20,18,17},
{15,16,16,14,1,1,30},{31,4,4,4,4,4,4},{17,17,17,17,17,17,14},
{17,17,17,17,17,10,4},{17,17,17,21,21,21,10},{17,17,10,4,10,17,17},
{17,17,10,4,4,4,4},{31,1,2,4,8,16,31},
{0,0,0,0,0,0,0},{4,4,4,4,4,0,4}
};
static void pixel(RG_Framebuffer *f,int x,int y,uint32_t c){
 if(!f||x<0||y<0||x>=f->width||y>=f->height)return;
 x += f->xoffset;
 y += f->yoffset;
 uint8_t *p=f->memory+(unsigned long)y*f->line_length+(unsigned long)x*(f->bpp/8);
 uint32_t v=0;
 if(f->red_length) v|=(((c>>16)&255u)*((1u<<f->red_length)-1u)/255u)<<f->red_offset;
 if(f->green_length) v|=(((c>>8)&255u)*((1u<<f->green_length)-1u)/255u)<<f->green_offset;
 if(f->blue_length) v|=((c&255u)*((1u<<f->blue_length)-1u)/255u)<<f->blue_offset;
 if(f->transp_length) v|=((1u<<f->transp_length)-1u)<<f->transp_offset;
 for(int i=0;i<f->bpp/8;i++) p[i]=(uint8_t)(v>>(8*i));
}
int rg_fb_open(RG_Framebuffer *f,const char *path){
 memset(f,0,sizeof(*f)); f->fd=open(path?path:"/dev/fb0",O_RDWR); if(f->fd<0)return -1;
 struct fb_fix_screeninfo fix; struct fb_var_screeninfo var;
 if(ioctl(f->fd,FBIOGET_FSCREENINFO,&fix)<0||ioctl(f->fd,FBIOGET_VSCREENINFO,&var)<0){close(f->fd);return -1;}
 if(var.bits_per_pixel!=16&&var.bits_per_pixel!=24&&var.bits_per_pixel!=32){close(f->fd);return -1;}
 f->width=var.xres;f->height=var.yres;f->bpp=var.bits_per_pixel;f->line_length=fix.line_length;f->memory_size=fix.smem_len;
 f->xoffset=var.xoffset;f->yoffset=var.yoffset;
 f->red_offset=var.red.offset;f->red_length=var.red.length;
 f->green_offset=var.green.offset;f->green_length=var.green.length;
 f->blue_offset=var.blue.offset;f->blue_length=var.blue.length;
 f->transp_offset=var.transp.offset;f->transp_length=var.transp.length;
 f->memory=mmap(0,f->memory_size,PROT_READ|PROT_WRITE,MAP_SHARED,f->fd,0);
 if(f->memory==MAP_FAILED){f->memory=0;close(f->fd);return -1;} return 0;
}
void rg_fb_close(RG_Framebuffer *f){if(f->memory)munmap(f->memory,f->memory_size);if(f->fd>=0)close(f->fd);memset(f,0,sizeof(*f));f->fd=-1;}
void rg_fb_clear(RG_Framebuffer *f,uint32_t c){for(int y=0;y<f->height;y++)for(int x=0;x<f->width;x++)pixel(f,x,y,c);}
void rg_fb_rect(RG_Framebuffer *f,int x,int y,int w,int h,uint32_t c){for(int j=0;j<h;j++)for(int i=0;i<w;i++)pixel(f,x+i,y+j,c);}
static int glyph(char c){if(c>='0'&&c<='9')return c-'0';if(c>='A'&&c<='Z')return 10+c-'A';if(c>='a'&&c<='z')return 10+c-'a';if(c=='-')return 37;return 36;}
void rg_fb_text(RG_Framebuffer *f,int x,int y,const char *s,int z,uint32_t c){
 if(z<1) z=1;
 for(;*s;s++,x+=6*z){
  int g=glyph(*s);
  for(int r=0;r<7;r++){
   for(int b=0;b<5;b++){
    if(font[g][r]&(1u<<(4-b))) rg_fb_rect(f,x+b*z,y+r*z,z,z,c);
   }
  }
 }
}
