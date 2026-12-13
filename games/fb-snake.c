/*
 * Receiver Games - framebuffer Snake
 *
 * Minimal Linux fbdev + evdev game. No SDL/X11/browser required.
 * Controls are Linux input key events (including an IR receiver driver
 * only if that driver exposes the remote as /dev/input/event*).
 */
#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <fcntl.h>
#include <linux/fb.h>
#include <linux/input.h>
#include <poll.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <time.h>
#include <unistd.h>

#define BOARD_W 20
#define BOARD_H 15
#define MAX_SNAKE (BOARD_W * BOARD_H)
#define INPUT_LIMIT 32
#define TICK_MS 145

typedef struct {
    int fd;
    struct fb_fix_screeninfo fix;
    struct fb_var_screeninfo var;
    uint8_t *memory;
    size_t length;
    unsigned cell;
    unsigned origin_x;
    unsigned origin_y;
} Display;

typedef struct { int x, y; } Point;

typedef struct {
    int fd;
    struct pollfd pollfd;
} InputDevice;

static Display display;
static InputDevice inputs[INPUT_LIMIT];
static size_t input_count;
static Point snake[MAX_SNAKE];
static size_t snake_length;
static Point food;
static int dx = 1, dy = 0;
static unsigned score;
static int game_over;

static uint32_t component(unsigned value, struct fb_bitfield field) {
    if (field.length == 0U) return 0U;
    const uint32_t max_value = (field.length >= 32U)
        ? UINT32_MAX : ((1U << field.length) - 1U);
    return ((value * max_value / 255U) << field.offset);
}

static uint32_t make_pixel(uint8_t r, uint8_t g, uint8_t b) {
    return component(r, display.var.red) |
           component(g, display.var.green) |
           component(b, display.var.blue) |
           component(255U, display.var.transp);
}

static void pixel(unsigned x, unsigned y, uint32_t color) {
    if (x >= display.var.xres || y >= display.var.yres) return;
    const unsigned bytes = display.var.bits_per_pixel / 8U;
    const size_t offset = (size_t)y * display.fix.line_length +
                          (size_t)x * bytes;
    if (offset + bytes > display.length) return;
    memcpy(display.memory + offset, &color, bytes);
}

static void rectangle(unsigned x, unsigned y, unsigned w, unsigned h,
                      uint32_t color) {
    const unsigned x_end = (x + w > display.var.xres)
        ? display.var.xres : x + w;
    const unsigned y_end = (y + h > display.var.yres)
        ? display.var.yres : y + h;
    for (unsigned py = y; py < y_end; ++py)
        for (unsigned px = x; px < x_end; ++px)
            pixel(px, py, color);
}

static void draw_cell(int x, int y, uint32_t color) {
    const unsigned inset = display.cell > 4U ? 2U : 0U;
    const unsigned size = display.cell - inset * 2U;
    rectangle(display.origin_x + (unsigned)x * display.cell + inset,
              display.origin_y + (unsigned)y * display.cell + inset,
              size, size, color);
}

static void draw_board(void) {
    const uint32_t background = make_pixel(8, 16, 27);
    const uint32_t grid = make_pixel(20, 39, 54);
    const uint32_t body = make_pixel(35, 156, 131);
    const uint32_t head = make_pixel(56, 214, 165);
    const uint32_t fruit = make_pixel(255, 190, 82);
    rectangle(0, 0, display.var.xres, display.var.yres, background);

    for (int y = 0; y < BOARD_H; ++y)
        for (int x = 0; x < BOARD_W; ++x)
            draw_cell(x, y, grid);

    draw_cell(food.x, food.y, fruit);
    for (size_t i = snake_length; i > 0; --i)
        draw_cell(snake[i - 1U].x, snake[i - 1U].y,
                  i == 1U ? head : body);
}

static int display_open(void) {
    display.fd = open("/dev/fb0", O_RDWR);
    if (display.fd < 0) {
        perror("open /dev/fb0");
        return -1;
    }
    if (ioctl(display.fd, FBIOGET_FSCREENINFO, &display.fix) < 0 ||
        ioctl(display.fd, FBIOGET_VSCREENINFO, &display.var) < 0) {
        perror("read framebuffer information");
        return -1;
    }
    if (display.var.bits_per_pixel != 16U &&
        display.var.bits_per_pixel != 24U &&
        display.var.bits_per_pixel != 32U) {
        fprintf(stderr, "Unsupported framebuffer depth: %u bpp\n",
                display.var.bits_per_pixel);
        return -1;
    }
    display.length = display.fix.smem_len;
    display.memory = mmap(NULL, display.length, PROT_READ | PROT_WRITE,
                          MAP_SHARED, display.fd, 0);
    if (display.memory == MAP_FAILED) {
        display.memory = NULL;
        perror("mmap framebuffer");
        return -1;
    }
    const unsigned cell_x = display.var.xres / BOARD_W;
    const unsigned cell_y = display.var.yres / BOARD_H;
    display.cell = cell_x < cell_y ? cell_x : cell_y;
    if (display.cell == 0U) {
        fprintf(stderr, "Framebuffer is too small\n");
        return -1;
    }
    display.origin_x = (display.var.xres - display.cell * BOARD_W) / 2U;
    display.origin_y = (display.var.yres - display.cell * BOARD_H) / 2U;
    return 0;
}

static void inputs_open(void) {
    char path[40];
    for (unsigned i = 0; i < INPUT_LIMIT; ++i) {
        (void)snprintf(path, sizeof(path), "/dev/input/event%u", i);
        const int fd = open(path, O_RDONLY | O_NONBLOCK);
        if (fd < 0) continue;
        inputs[input_count].fd = fd;
        inputs[input_count].pollfd.fd = fd;
        inputs[input_count].pollfd.events = POLLIN;
        inputs[input_count].pollfd.revents = 0;
        ++input_count;
    }
    if (input_count == 0U)
        fprintf(stderr, "No /dev/input/event* device found; game will wait for input.\n");
}

static void inputs_close(void) {
    for (size_t i = 0; i < input_count; ++i) close(inputs[i].fd);
}

static void spawn_food(void) {
    int valid = 0;
    while (!valid) {
        valid = 1;
        food.x = rand() % BOARD_W;
        food.y = rand() % BOARD_H;
        for (size_t i = 0; i < snake_length; ++i) {
            if (snake[i].x == food.x && snake[i].y == food.y) {
                valid = 0;
                break;
            }
        }
    }
}

static void reset_game(void) {
    snake_length = 3U;
    snake[0] = (Point){BOARD_W / 2, BOARD_H / 2};
    snake[1] = (Point){BOARD_W / 2 - 1, BOARD_H / 2};
    snake[2] = (Point){BOARD_W / 2 - 2, BOARD_H / 2};
    dx = 1;
    dy = 0;
    score = 0U;
    game_over = 0;
    spawn_food();
    draw_board();
    puts("Snake started. Arrows/WASD move; Enter restarts after game over; Esc exits.");
}

static void set_direction(unsigned key) {
    int next_x = dx, next_y = dy;
    switch (key) {
        case KEY_UP: case KEY_W: next_x = 0; next_y = -1; break;
        case KEY_DOWN: case KEY_S: next_x = 0; next_y = 1; break;
        case KEY_LEFT: case KEY_A: next_x = -1; next_y = 0; break;
        case KEY_RIGHT: case KEY_D: next_x = 1; next_y = 0; break;
        default: return;
    }
    if (!(next_x == -dx && next_y == -dy)) {
        dx = next_x;
        dy = next_y;
    }
}

static int read_controls(void) {
    int should_exit = 0;
    for (size_t i = 0; i < input_count; ++i) {
        if ((inputs[i].pollfd.revents & POLLIN) == 0) continue;
        struct input_event event;
        while (read(inputs[i].fd, &event, sizeof(event)) == (ssize_t)sizeof(event)) {
            if (event.type != EV_KEY || event.value != 1) continue;
            if (event.code == KEY_ESC) should_exit = 1;
            else if (event.code == KEY_ENTER && game_over) reset_game();
            else if (!game_over) set_direction(event.code);
        }
        inputs[i].pollfd.revents = 0;
    }
    return should_exit;
}

static void update_game(void) {
    Point next = {snake[0].x + dx, snake[0].y + dy};
    if (next.x < 0 || next.x >= BOARD_W ||
        next.y < 0 || next.y >= BOARD_H) {
        game_over = 1;
        puts("Game over. Press Enter to play again or Esc to exit.");
        return;
    }
    const int eating = next.x == food.x && next.y == food.y;
    const size_t collision_limit = eating ? snake_length : snake_length - 1U;
    for (size_t i = 0; i < collision_limit; ++i) {
        if (snake[i].x == next.x && snake[i].y == next.y) {
            game_over = 1;
            puts("Game over. Press Enter to play again or Esc to exit.");
            return;
        }
    }
    if (eating && snake_length < MAX_SNAKE) ++snake_length;
    for (size_t i = snake_length - 1U; i > 0U; --i)
        snake[i] = snake[i - 1U];
    snake[0] = next;
    if (eating) {
        ++score;
        spawn_food();
        printf("Score: %u\n", score);
    }
    draw_board();
}

int main(void) {
    srand((unsigned)time(NULL));
    if (display_open() != 0) return 1;
    inputs_open();
    reset_game();

    int running = 1;
    while (running) {
        const int result = poll(
            input_count ? &inputs[0].pollfd : NULL,
            (nfds_t)input_count, TICK_MS);
        if (result < 0 && errno != EINTR) {
            perror("poll input");
            break;
        }
        if (read_controls()) running = 0;
        if (!game_over) update_game();
    }

    inputs_close();
    if (display.memory != NULL) munmap(display.memory, display.length);
    if (display.fd >= 0) close(display.fd);
    return 0;
}
