#ifndef RG_FB_H
#define RG_FB_H
#include <stdint.h>
typedef struct {
    int fd, width, height, bpp, line_length;
    int xoffset, yoffset;
    unsigned red_offset, red_length;
    unsigned green_offset, green_length;
    unsigned blue_offset, blue_length;
    unsigned transp_offset, transp_length;
    uint8_t *memory;
    unsigned long memory_size;
} RG_Framebuffer;
int rg_fb_open(RG_Framebuffer *fb, const char *path);
void rg_fb_close(RG_Framebuffer *fb);
void rg_fb_clear(RG_Framebuffer *fb, uint32_t rgb);
void rg_fb_rect(RG_Framebuffer *fb, int x, int y, int w, int h, uint32_t rgb);
void rg_fb_text(RG_Framebuffer *fb, int x, int y, const char *s, int scale, uint32_t rgb);
#endif
