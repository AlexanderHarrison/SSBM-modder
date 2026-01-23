#include <unistd.h>
#include <pthread.h>
#include <errno.h>
#include <math.h>

#include "../vendor/RGFW.h"
#include "../vendor/stb_truetype.h"
#include "../vendor/nfd.h"
#include "uir.h"
#include "dat.h"

#define ERR(...) fprintf(stderr, __VA_ARGS__)
#define PAD_IN 2.f

#define countof(A) (sizeof(A)/sizeof(*(A)))
typedef uint8_t U8;
typedef uint16_t U16;
typedef uint32_t U32;
typedef uint64_t U64;
typedef int8_t I8;
typedef int16_t I16;
typedef int32_t I32;
typedef int64_t I64;
typedef float F32;
typedef double F64;

#define Key_A (1ull << 1)
#define Key_B (1ull << 2)
#define Key_C (1ull << 3)
#define Key_D (1ull << 4)
#define Key_E (1ull << 5)
#define Key_F (1ull << 6)
#define Key_G (1ull << 7)
#define Key_H (1ull << 8)
#define Key_I (1ull << 9)
#define Key_J (1ull << 10)
#define Key_K (1ull << 11)
#define Key_L (1ull << 12)
#define Key_M (1ull << 13)
#define Key_N (1ull << 14)
#define Key_O (1ull << 15)
#define Key_P (1ull << 16)
#define Key_Q (1ull << 17)
#define Key_R (1ull << 18)
#define Key_S (1ull << 19)
#define Key_T (1ull << 20)
#define Key_U (1ull << 21)
#define Key_V (1ull << 22)
#define Key_W (1ull << 23)
#define Key_X (1ull << 24)
#define Key_Y (1ull << 25)
#define Key_Z (1ull << 26)
#define Key_1 (1ull << 27)
#define Key_2 (1ull << 28)
#define Key_3 (1ull << 29)
#define Key_4 (1ull << 30)
#define Key_5 (1ull << 31)
#define Key_6 (1ull << 32)
#define Key_7 (1ull << 33)
#define Key_8 (1ull << 34)
#define Key_9 (1ull << 35)
#define Key_0 (1ull << 36)
#define Key_Enter (1ull << 37)
#define Key_Escape (1ull << 38)
#define Key_Backspace (1ull << 39)
#define Key_Tab (1ull << 40)
#define Key_Space (1ull << 41)
#define Key_Minus (1ull << 42)
#define Key_Equals (1ull << 43)
#define Key_LeftBracket (1ull << 44)
#define Key_RightBracket (1ull << 45)
#define Key_Backslash (1ull << 46)
#define Key_Semicolon (1ull << 47)
#define Key_Apostrophe (1ull << 48)
#define Key_Grave (1ull << 49)
#define Key_Comma (1ull << 50)
#define Key_Period (1ull << 51)
#define Key_Slash (1ull << 52)
#define Key_Ctrl (1ull << 53)
#define Key_Shift (1ull << 54)
#define Key_Alt (1ull << 55)

static const U64 key_is_printable = 0x1FFE1FFFFFFFFE;

static const U8 keymap[256] = {
    [RGFW_a] = 1,
    [RGFW_b] = 2,
    [RGFW_c] = 3,
    [RGFW_d] = 4,
    [RGFW_e] = 5,
    [RGFW_f] = 6,
    [RGFW_g] = 7,
    [RGFW_h] = 8,
    [RGFW_i] = 9,
    [RGFW_j] = 10,
    [RGFW_k] = 11,
    [RGFW_l] = 12,
    [RGFW_m] = 13,
    [RGFW_n] = 14,
    [RGFW_o] = 15,
    [RGFW_p] = 16,
    [RGFW_q] = 17,
    [RGFW_r] = 18,
    [RGFW_s] = 19,
    [RGFW_t] = 20,
    [RGFW_u] = 21,
    [RGFW_v] = 22,
    [RGFW_w] = 23,
    [RGFW_x] = 24,
    [RGFW_y] = 25,
    [RGFW_z] = 26,
    [RGFW_1] = 27,
    [RGFW_2] = 28,
    [RGFW_3] = 29,
    [RGFW_4] = 30,
    [RGFW_5] = 31,
    [RGFW_6] = 32,
    [RGFW_7] = 33,
    [RGFW_8] = 34,
    [RGFW_9] = 35,
    [RGFW_0] = 36,
    [RGFW_enter] = 37,
    [RGFW_escape] = 38,
    [RGFW_backSpace] = 39,
    [RGFW_tab] = 40,
    [RGFW_space] = 41,
    [RGFW_minus] = 42,
    [RGFW_equals] = 43,
    [RGFW_bracket] = 44,
    [RGFW_closeBracket] = 45,
    [RGFW_backSlash] = 46,
    [RGFW_semicolon] = 47,
    [RGFW_apostrophe] = 48,
    [RGFW_backtick] = 49,
    [RGFW_comma] = 50,
    [RGFW_period] = 51,
    [RGFW_slash] = 52,
    [RGFW_controlL] = 53,
    [RGFW_controlR] = 53,
    [RGFW_shiftL] = 54,
    [RGFW_shiftR] = 54,
    [RGFW_altL] = 55,
    [RGFW_altR] = 55,
};

#define MouseButton_L (1u << 0)
#define MouseButton_M (1u << 1)
#define MouseButton_R (1u << 2)

typedef stbtt_packedchar FontSize;

static inline U64 hash_ptr(const void *ptr) { return (U64)ptr; }

typedef struct TextInput {
    char buf[64];
    size_t len;
    U32 cursor;
} TextInput;

typedef struct Ctx {
    // ----------------------
    // Read/Write

    bool running;
    RGFW_mouseIcons cursor_icon;
    U32 flags;

    UIR_DrawCmd *drawcmds;
    U32 drawcmd_count;

    RGBA colour_bg;
    RGBA colour_bg_l;
    RGBA colour_mid_d;
    RGBA colour_mid_l;
    RGBA colour_fg;
    RGBA colour_red;
    RGBA colour_blue;
    RGBA colour_green;
    RGBA colour_yellow;
    
    U64 focus_hash;
    union {
        TextInput text_input;
    } focus_data;
    
    // ----------------------
    // Read Only

    F32 window_w, window_h;
    F32 mouse_x, mouse_y;
    
    U32 mouse_pressed;
    U32 mouse_down;
    F32 mouse_scroll;
    U64 key_pressed;
    U64 key_down;

    U8 raw_key_presses[7];
    U8 raw_key_press_count;

    UIR *uir;
    
    unsigned char *font_bitmap;
    FontSize *font_large;
    FontSize *font_small;

    RGFW_window* win;
    RGFW_monitor mon;
    RGFW_surface* surface;
    U8 *surface_buffer;

    RGFW_mouseIcons cursor_icon_prev;
} Ctx;

#define TEXT(s) (Text) { .ptr = s, .len = sizeof(s)-1 }

// TODO: is this really necessary? When in Rome...
typedef struct Text {
    const char *ptr;
    size_t len;
} Text;

// ---------------------------
// UI stuff

#define FONT_BITMAP_SIZE 512

static inline UIR_Rect rect_split_u(UIR_Rect *r, F32 size, F32 padding) {
    UIR_Rect out = { r->x0, r->y0, r->x1, r->y0 + size };
    r->y0 += size + padding;
    return out;
}

static inline UIR_Rect rect_split_d(UIR_Rect *r, F32 size, F32 padding) {
    UIR_Rect out = { r->x0, r->y1 - size, r->x1, r->y1 };
    r->y1 -= size + padding;
    return out;
}

static inline UIR_Rect rect_split_l(UIR_Rect *r, F32 size, F32 padding) {
    UIR_Rect out = { r->x0, r->y0, r->x0 + size, r->y1 };
    r->x0 += size + padding;
    return out;
}

static inline UIR_Rect rect_split_r(UIR_Rect *r, F32 size, F32 padding) {
    UIR_Rect out = { r->x1 - size, r->y0, r->x1, r->y1 };
    r->x1 -= size + padding;
    return out;
}

static inline UIR_Rect rect_centre_v(UIR_Rect *r, F32 size) {
    F32 diff = (r->x1 - r->x0 - size) * 0.5f;
    UIR_Rect out = { r->x0 + diff, r->y0, r->x1 - diff, r->y1 };
    return out;
}

static inline UIR_Rect rect_centre_h(UIR_Rect *r, F32 size) {
    F32 diff = (r->y1 - r->y0 - size) * 0.5f;
    UIR_Rect out = { r->x0, r->y0 + diff, r->x1, r->y1 - diff };
    return out;
}

static inline UIR_Rect rect_centre(UIR_Rect *r, F32 size_x, F32 size_y) {
    F32 diff_x = (r->x1 - r->x0 - size_x) * 0.5f;
    F32 diff_y = (r->y1 - r->y0 - size_y) * 0.5f;
    UIR_Rect out = { r->x0 + diff_x, r->y0 + diff_y, r->x1 - diff_x, r->y1 - diff_y };
    return out;
}

static inline UIR_Rect rect_grow(UIR_Rect *r, F32 size) {
    UIR_Rect t = *r;
    t.x0 -= size;
    t.y0 -= size;
    t.x1 += size;
    t.y1 += size;
    return t;
}

// ---------------------------
// UI Elements

enum {
    Button_Hovered   = (1u << 0),
    Button_Pressed_L = (1u << 1),
    Button_Pressed_R = (1u << 2),
    Button_Down_L    = (1u << 3),
    Button_Down_R    = (1u << 4),
    
    Button_Pressed = Button_Pressed_L | Button_Pressed_R,
    Button_Down = Button_Down_L | Button_Down_R,
};

// DOES NOT ACCOUNT FOR NEWLINES YET
static void measure_text(F32 *width, F32 *height, FontSize *font, Text text) {
    F32 w = 0;
    F32 y0 = 0;
    F32 y1 = 0;

    for (U32 i = 0; i < text.len; ++i) {
        U8 c = text.ptr[i];
        stbtt_packedchar *info = &font[c];
        w += info->xadvance;
        if (info->yoff < y0) y0 = info->yoff;
        if (info->yoff2 > y1) y1 = info->yoff2;
    }

    *width = w;
    *height = y1 - y0;
}

static void add_text(Ctx *ctx, FontSize *font, UIR_Rect *r, Text text, RGBA colour) {
    F32 x = r->x0;
    F32 y = r->y1;

    for (U32 i = 0; i < text.len; ++i) {
        U8 c = text.ptr[i];
        stbtt_aligned_quad q;
        stbtt_GetPackedQuad(font, FONT_BITMAP_SIZE, FONT_BITMAP_SIZE, (int)c, &x, &y, &q, true);
        
        ctx->drawcmds[ctx->drawcmd_count++] = (UIR_DrawCmd) { .image = {
            .type = UIR_DRAW_IMAGE_A,
            .tint_colour = colour,
            .rect = { q.x0, q.y0, q.x1, q.y1 },
            .data = &ctx->font_bitmap[(U32)(q.t0 * (FONT_BITMAP_SIZE*FONT_BITMAP_SIZE) + q.s0 * FONT_BITMAP_SIZE)],
            .data_stride = FONT_BITMAP_SIZE,
            .scale = 1,
        }};
    }
    
    r->x0 = x;
}

// centred text
static void add_text_c(Ctx *ctx, FontSize *font, UIR_Rect *r, Text text, RGBA colour) {
    F32 width, height;
    measure_text(&width, &height, font, text);
    UIR_Rect v = rect_centre(r, width, height);
    add_text(ctx, font, &v, text, colour);
}

static inline bool rect_contains_mouse(Ctx *ctx, UIR_Rect *r) {
    F32 mx = ctx->mouse_x;
    F32 my = ctx->mouse_y;
    UIR_Rect rect = *r;
    return rect.x0 <= mx && mx <= rect.x1 && rect.y0 <= my && my <= rect.y1;
}

static U32 run_button(Ctx *ctx, UIR_Rect *r) {
    U32 flags = 0;
    if (rect_contains_mouse(ctx, r)) {
        flags |= Button_Hovered;
        if (ctx->mouse_pressed & MouseButton_L) { flags |= Button_Pressed_L; ctx->mouse_pressed &= ~MouseButton_L; }
        if (ctx->mouse_pressed & MouseButton_R) { flags |= Button_Pressed_R; ctx->mouse_pressed &= ~MouseButton_R; }
        if (ctx->mouse_down & MouseButton_L) flags |= Button_Down_L;
        if (ctx->mouse_down & MouseButton_R) flags |= Button_Down_R;
    }

    if (flags & Button_Hovered)
        ctx->cursor_icon = RGFW_mousePointingHand;

    return flags;
}

static void draw_button(Ctx *ctx, UIR_Rect *r, U32 flags) {
    UIR_Rect rect = *r;
    if (flags & Button_Down) {
        rect.x0 += 2.f;
        rect.y0 += 2.f;
        rect.x1 -= 2.f;
        rect.y1 -= 2.f;
    }

    ctx->drawcmds[ctx->drawcmd_count++] = (UIR_DrawCmd) { .shape = {
        .type = UIR_DRAW_SHAPE_RECT,
        .rect = rect,
        .fill_colour = (flags & Button_Hovered) ? ctx->colour_mid_d : ctx->colour_bg,
        .outline_colour = ctx->colour_fg,
        .outline_radius = 1,
        .corner_radius = 5,
    }};
}

static U32 add_button(Ctx *ctx, UIR_Rect *r) {
    U32 flags = run_button(ctx, r);
    draw_button(ctx, r, flags);
    return flags;
}

static U32 add_text_button(Ctx *ctx, UIR_Rect *r, Text text) {
    U32 flags = add_button(ctx, r);
    add_text_c(ctx, ctx->font_small, r, text, ctx->colour_fg);
    return flags;
}

static void add_bg_rect(Ctx *ctx, UIR_Rect *v) {
    ctx->drawcmds[ctx->drawcmd_count++] = (UIR_DrawCmd) { .shape = {
        .type = UIR_DRAW_SHAPE_RECT,
        .rect = *v,
        .fill_colour = ctx->colour_bg_l,
        .corner_radius = 5,
    }};
}

void small_memmove(char *dst, char *src, size_t size) {
    if (dst < src) {
        for (size_t i = 0; i < size; ++i)
            dst[i] = src[i];
    } else {
        for (size_t i = 0; i < size; ++i)
            dst[size - i - 1] = src[size - i - 1];
    }
}

// returns true if the text has changed and places modified text in focus_data.text_input.
static bool run_text_input(Ctx *ctx, UIR_Rect *v, U64 focus_hash, Text text) {
    FontSize *font = ctx->font_small;
    TextInput *ip = &ctx->focus_data.text_input;

    U32 flags = run_button(ctx, v);

    if ((flags & Button_Pressed) && ctx->focus_hash != focus_hash) {
        ctx->focus_hash = focus_hash;
        size_t len = text.len < countof(ip->buf) ? text.len : countof(ip->buf);
        memcpy(ip->buf, text.ptr, len);
        ip->len = len;
    }
    
    U32 draw_flags = flags;
    if (ctx->focus_hash == focus_hash) draw_flags |= Button_Hovered;
    draw_button(ctx, v, draw_flags);

    Text display_text;
    if (ctx->focus_hash == focus_hash) {
        display_text = (Text) { ip->buf, ip->len };
    } else {
        display_text = text;
    }

    F32 width, height;
    measure_text(&width, &height, font, display_text);
    
    UIR_Rect actual_text_rect = *v;
    F32 y_change = (v->y1 - v->y0 - height) / 2;
    actual_text_rect.y0 += y_change;
    actual_text_rect.y1 -= y_change;
    actual_text_rect.x0 += 5;
    
    UIR_Rect text_rect = actual_text_rect;
    add_text(ctx, font, &text_rect, display_text, ctx->colour_fg);

    if (flags & Button_Pressed) {
        // find closest cursor position to click
        // DOES NOT HANDLE MULTILINE TEXT for now
        F32 x = actual_text_rect.x0;
        F32 y = (actual_text_rect.y0 + actual_text_rect.y1) / 2;
        U32 nearest_cursor = 0;
        F32 min_dist = 10000000.f;
        U32 i = 0;
        for (;;) {
            F32 dx = ctx->mouse_x - x;
            F32 dy = ctx->mouse_y - y;
            F32 this_dist = dx*dx + dy*dy;
            if (this_dist < min_dist) {
                nearest_cursor = i;
                min_dist = this_dist;
            }
            
            if (i == ip->len) break;
        
            U8 c = ip->buf[i];
            stbtt_packedchar *info = &font[c];
            x += info->xadvance;

            i++;
        }

        ip->cursor = nearest_cursor;
    }

    F32 text_start = actual_text_rect.x0;
    
    if (ctx->focus_hash == focus_hash) {
        if (ip->cursor > ip->len)
            ip->cursor = (U32)ip->len;

        // draw cursor
        F32 x = text_start;
        for (U32 i = 0; i < ip->cursor; ++i) {
            U8 c = ip->buf[i];
            stbtt_packedchar *info = &font[c];
            x += info->xadvance;
        }
        x = (F32)(U32)x;
        ctx->drawcmds[ctx->drawcmd_count++] = (UIR_DrawCmd) { .shape = {
            .type = UIR_DRAW_SHAPE_RECT,
            .rect = (UIR_Rect) {
                x - 1, actual_text_rect.y1 + font['0'].yoff - 2,
                x + 1, actual_text_rect.y1 + font['0'].yoff2 + 2,
            },
            .fill_colour = ctx->colour_fg,
        }};
            
        // modify text
        bool shift = ctx->key_down & Key_Shift;
        bool ctrl = ctx->key_down & Key_Ctrl;
        
        for (U8 i = 0; i < ctx->raw_key_press_count; ++i) {
            U8 ascii_key = ctx->raw_key_presses[i];
            U64 key = 1ull << keymap[ascii_key];
            
            if (key & key_is_printable) {
                if (!ctrl) {
                    if (shift && 'a' <= ascii_key && ascii_key <= 'z') {
                        ascii_key = ascii_key - 'a' + 'A';
                        key = keymap[ascii_key];
                    }
    
                    if (ip->len < countof(ip->buf)) {
                        small_memmove(
                            &ip->buf[ip->cursor + 1],
                            &ip->buf[ip->cursor],
                            ip->len - ip->cursor
                        );
                        ip->len++;
                        ip->buf[ip->cursor++] = ascii_key;
    
                        return true;
                    }
                }
            } else if (ascii_key == RGFW_backSpace) {
                if (ip->cursor) {
                    if (!ctrl) {
                        small_memmove(
                            &ip->buf[ip->cursor - 1],
                            &ip->buf[ip->cursor],
                            ip->len - ip->cursor
                        );
                        ip->len--;
                        ip->cursor--;
                        return true;
                    } else {
                        small_memmove(
                            &ip->buf[0],
                            &ip->buf[ip->cursor],
                            ip->len - ip->cursor
                        );
                        ip->len -= ip->cursor;
                        ip->cursor = 0;
                        return true;
                    }
                }
            } else if (ascii_key == RGFW_escape) {
                ctx->focus_hash = 0;
            }
        }
    }
    
    return false;
}

// ---------------------------
// Utilities

typedef struct {
    struct timespec start;
} Timer;

Timer timer_start(void) {
    Timer t;
    clock_gettime(CLOCK_MONOTONIC, &t.start);
    return t;
}

void timer_elapsed(Timer* timer, const char *label) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    t.tv_sec -= timer->start.tv_sec;
    t.tv_nsec -= timer->start.tv_nsec;

    if (t.tv_sec)
        printf("%s: %fs\n", label, (F64)t.tv_sec + (F64)t.tv_nsec / 1000000000.0);
    else
        printf("%s: %fus\n", label, (F64)t.tv_nsec / 1000.0);
    *timer = timer_start();
}

typedef struct {
    pthread_t thread;
    const char *extensions;
    char *outpath;
    bool running;
    bool finished;
    nfdresult_t result;
} OpenFile;

static void *open_file_inner(void *arg) {
    OpenFile *open = arg;
    open->result = NFD_OpenDialog(open->extensions, NULL, &open->outpath);
    if (open->result == NFD_OKAY)
        open->finished = true;
    else if (open->result == NFD_ERROR)
        ERR("Error opening file: %s\n", NFD_GetError());
    open->running = false;
    return NULL;
}

static void open_file(OpenFile *open) {
    if (open->running) return;
    int result = pthread_create(&open->thread, NULL, open_file_inner, open);
    if (result == 0)
        open->running = true;
    else
        ERR("Error spawning pthread: %s\n", strerror(result));
}

static bool is_path_separator(char c) {
    #ifdef _WIN32
        return c == '\\' || c == '/';
    #else
        return c == '/';
    #endif
}

static Text get_filename(const char *path) {
    // TODO: iter backwards would be faster

    if (path == NULL)
        return (Text) {0};

    Text name = { path, 0 };
    for (;;) {
        char c = name.ptr[name.len];
        if (c == 0)
            break;
        if (is_path_separator(c)) {
            name.ptr += name.len + 1;
            name.len = 0;
        } else {
            name.len++;
        }
    }
    
    return name;
}

static const char hexdigit[16] = "0123456789ABCDEF";
static Text hex_str(char buf[8], uint32_t n) {
    for (uint32_t i = 0; i < 8; ++i)
        buf[i] = hexdigit[(n >> (28 - i*4)) & 0xF];
    
    for (uint32_t i = 0; i < 7; ++i) {
        if (buf[i] != '0')
            return (Text) { &buf[i], 8 - i };
    }
    return (Text) { &buf[7], 1 };
}

static Text u32_str(char *buf, U32 n) {
    Text t = { buf, 0 };
    
    do {
        U32 d = n % 10;
        n /= 10;
        buf[t.len++] = '0' + (U8)d;
    } while (n);
    
    for (U32 i = 0; i < t.len/2; ++i) {
        char a = buf[i];
        char b = buf[t.len - i - 1];
        buf[i] = b;
        buf[t.len - i - 1] = a;
    }

    return t;
}

static Text i32_str(char *buf, I32 n) {
    size_t len = 0;
    U32 un;
    if (n < 0) {
        buf[len++] = '-';
        un = (U32)(-n);
    } else {
        un = (U32)n;
    }
    len += u32_str(buf+len, un).len;
    Text t = { buf, len };
    return t;
}

static I32 str_i32(char *buf, size_t len) {
    if (len == 0) return 0;
    I32 sign = 1;
    if (*buf == '-') {
        sign = -1;
        buf++;
        len--;
    }
    
    I32 n = 0;
    for (;;) {
        if (len == 0)
            break;
        char c = *buf;
        buf++;
        len--;
        if ('0' <= c && c <= '9')
            n = n * 10 + (I32)(c - '0');
    }
    
    n *= sign;
    return n;
}

static F32 str_f32(const char *buf, size_t len) {
    if (len == 0) return 0;
    F32 sign = 1;
    if (*buf == '-') {
        sign = -1;
        buf++;
        len--;
    }
    
    U64 int_before_decimal = 0;
    for (;;) {
        if (len == 0)
            break;
        char c = *buf;
        buf++;
        len--;
        if ('0' <= c && c <= '9')
            int_before_decimal = int_before_decimal * 10 + (U64)(c - '0');
        if (c == '.')
            break;
    }
    
    static const F64 divisors[] = { 1.0, 0.1, 0.01, 0.001, 0.0001, 0.00001, 0.000001, 0.0000001 };
    U64 int_after_decimal = 0;
    U64 fractional_digits_count = 0;
    for (;;) {
        if (len == 0)
            break;
        char c = *buf;
        buf++;
        len--;
        if ('0' <= c && c <= '9') {
            int_after_decimal = int_after_decimal * 10 + (U64)(c - '0');
            fractional_digits_count++;
            if (fractional_digits_count == countof(divisors))
                break;
        }
    }

    F64 int_part = (F64)int_before_decimal;
    F64 fract_part = (F64)int_after_decimal * divisors[fractional_digits_count];
    F32 n = sign * (F32)(int_part + fract_part);
    return n;
}

static Text f32_str(char *buf, F32 n, U32 decimal_count) {
    int class = fpclassify(n);
    Text t = { buf, 0 };
    
    static const F32 power_of_10[] = {1, 10, 100, 1000, 10000, 100000, 1000000, 10000000, 100000000, 1000000000, 10000000000};
    switch (class) {
        case FP_ZERO:
        case FP_NORMAL: {
            I32 ipart = (I32)n;
            t.len = i32_str(buf, ipart).len;
            buf[t.len++] = '.';

            if (decimal_count >= countof(power_of_10))
                decimal_count = countof(power_of_10)-1;
            
            F32 dpart = n - (F32)ipart;
            U32 m = (U32)(dpart * power_of_10[decimal_count] + 0.5f);

            for (U32 i = 0; i < decimal_count; ++i) {
                U32 d = m % 10;
                m /= 10;
                buf[t.len++] = '0' + (U8)d;
            }

            for (U32 i = 0; i < decimal_count/2; ++i) {
                char a = buf[t.len - decimal_count + i];
                char b = buf[t.len - i - 1];
                buf[t.len - decimal_count + i] = b;
                buf[t.len - i - 1] = a;
            }
            
            // remove trailing zeroes
            for (;;) {
                if (t.len == 0) break;
                if (buf[t.len-1] != '0') break;
                t.len--;
            }
            // remove trailing period
            if (t.len && buf[t.len-1] == '.') t.len--;
        } break;
        case FP_NAN: {
            memcpy(buf, "NaN", 3);
            t.len = 3;
        } break;
        case FP_INFINITE: {
            if (n < 0) {
                memcpy(buf, "-Inf", 4);
                t.len = 4;
            } else {
                memcpy(buf, "Inf", 3);
                t.len = 3;
            }
        } break;
        case FP_SUBNORMAL: {
            memcpy(buf, "SubN", 4);
            t.len = 4;
        } break;
    }

    return t;
}

// ---------------------------
// Char Modder

typedef enum ObjKind {
    Obj_None = 0,
    Obj_FighterData,
    Obj_FighterCommonAttributes,
} ObjKind;

typedef struct Dat {
    DatFile file;
    U32 *object_open_packed;
    DatRef selected_object_offset;
    ObjKind selected_object_kind;
    F32 hexedit_scroll;
    F32 tree_scroll;
    F32 modify_scroll;
    char *load_path;
    char *save_path;
} Dat;

static U8 scratch[128ULL << 20];

static U32 open_dat_count;
static Dat open_dats[256];

static void close_dat(Dat *dat) {
    dat_file_destroy(&dat->file);
    free(dat->load_path);
    free(dat->save_path);
    free(dat->object_open_packed);
    memset(dat, 0, sizeof(*dat));
    memmove(dat, dat+1, (size_t)(open_dats + open_dat_count - dat - 1) * sizeof(*dat));
    open_dat_count--;
}

static Dat *open_dat_path(const char *path) {
    FILE *file = NULL;

    if (open_dat_count == countof(open_dats)) {
        ERR("Error: too many dat files open!\n");
        goto finish_open_dat;
    }
    
    file = fopen(path, "rb");
    if (file == NULL) {
        ERR("Error: Could not open path '%s': %s!\n", path, strerror(errno));
        goto finish_open_dat;
    }

    size_t size = fread(scratch, 1, sizeof(scratch), file);
    while (feof(file) == 0) {
        int error = ferror(file);
        if (error) {
            ERR("Error: Failed to read file '%s': %s!\n", path, strerror(error));
            goto finish_open_dat;
        }
        size += fread(scratch + size, 1, sizeof(scratch) - size, file);
    }

    Dat *dat = &open_dats[open_dat_count];
    memset(dat, 0, sizeof(*dat));

    DAT_RET dat_ret = dat_file_import(scratch, (U32)size, &dat->file);
    if (dat_ret) {
        ERR("Error: Failed to import dat file '%s': %s!\n", path, dat_return_string(dat_ret));
        goto finish_open_dat;
    }
    
    dat->load_path = strdup(path);
    U32 count = (dat->file.object_count + 31) / 32; 
    dat->object_open_packed = calloc(count, sizeof(U32));
    
    open_dat_count++;
    return dat;
    
    finish_open_dat:
    if (file)
        fclose(file);
    return NULL;
}

static void run_no_open_dats(Ctx *ctx, UIR_Rect *v) {
    // open dat file button
    UIR_Rect button_v = rect_centre(v, 110, 30);
    {
        static OpenFile open_dat = { .extensions = "dat" };
        if (add_text_button(ctx, &button_v, TEXT("Open Dat File")) & Button_Pressed)
            open_file(&open_dat);

        if (open_dat.finished) {
            open_dat.finished = false;
            open_dat_path(open_dat.outpath);
        }
    }

    // startup label
    UIR_Rect hello_v = { v->x0, v->y0, v->x1, button_v.y0 };
    add_text_c(ctx, ctx->font_large, &hello_v, TEXT("SSBM Character Modder"), ctx->colour_fg);
}

static void set_selected_object(Dat *dat, DatRef object_offset, ObjKind kind) {
    dat->selected_object_offset = object_offset;
    dat->selected_object_kind = kind;
    dat->hexedit_scroll = 0;
    dat->modify_scroll = 0;
}

static void add_object(Ctx *ctx, UIR_Rect *v, Dat *dat, F32 *scroll_left, U32 offset_in_parent, DatRef object_offset) {
    if (v->x0 > v->x1) return;
    if (v->y0 > v->y1) return;
    
    F32 local_scroll = *scroll_left;
    bool shown = *scroll_left <= 0;
    *scroll_left -= 1;

    // TODO: binary search
    U32 object_idx = 0xFFFFFFFF;
    for (U32 i = 0; i < dat->file.object_count; ++i) {
        if (dat->file.objects[i] == object_offset) {
            object_idx = i;
            break;
        }
    }
    if (object_idx == 0xFFFFFFFF)
        return;

    UIR_Rect row_v;
    if (shown)
        row_v = rect_split_u(v, 15.f, PAD_IN);
    else
        row_v = rect_split_u(v, 0, 0);

    U32 object_size = 0;
    {
        DatSlice object_slice;
        DAT_RET ret = dat_obj_location(&dat->file, object_offset, &object_slice);
        if (ret != DAT_SUCCESS) {
            if (shown)
                add_text(ctx, ctx->font_small, &row_v, TEXT("Error: No Object"), ctx->colour_blue);
            return;
        }
        
        // dat_obj_location returns the object containing this pointer,
        // so we reduce the size accordingly if necessary.
        object_size = object_slice.offset + object_slice.size - object_offset;
    }

    bool opened = dat->object_open_packed[object_idx / 32] & (1u << (object_idx % 32));
    
    U32 child_count = 0;
    {
        F32 v_x0 = v->x0;
        v->x0 += 15.f; 
    
        // find pointers in object using relocation array
        U32 reloc_idx = dat_file_reloc_idx(&dat->file, object_offset);
        for (;;) {
            // don't read past reloc_targets end
            if (reloc_idx >= dat->file.reloc_count)
                break;

            DatRef reloc_ptr = dat->file.reloc_targets[reloc_idx++];

            // don't read past object end
            if (reloc_ptr + 4 > object_offset + object_size)
                break;
            
            DatRef sub_ptr;
            DAT_RET ret = dat_obj_read_ref(&dat->file, reloc_ptr, &sub_ptr);
            if (ret != DAT_SUCCESS)
                break;
            child_count++;
            if (opened)
                add_object(ctx, v, dat, scroll_left, reloc_ptr - object_offset, sub_ptr);
        }

        v->x0 = v_x0; 
    }
    
    // print info
    if (shown) {
        UIR_Rect text_v = row_v;
    
        // find text colour
        bool selected = dat->selected_object_offset == object_offset;
    
        RGBA text_colour;
        if (selected) text_colour = ctx->colour_green;
        else if (child_count || opened) text_colour = ctx->colour_fg;
        else text_colour = ctx->colour_mid_l;
        
        // print object offset in parent
        if (offset_in_parent != 0xFFFFFFFF) {
            char buf[10] = "________: ";
            Text ofp_text = hex_str(buf, offset_in_parent);
            ofp_text.len += 2;
            add_text(ctx, ctx->font_small, &text_v, ofp_text, text_colour);
    
            if (text_v.x0 < v->x0 + 30.f) text_v.x0 = v->x0 + 30.f;
        }
    
        // print object size
        {
            char buf[8];
            Text size_text = hex_str(buf, object_size);
            add_text(ctx, ctx->font_small, &text_v, size_text, text_colour);
    
            if (text_v.x0 < v->x0 + 80.f) text_v.x0 = v->x0 + 80.f;
        }
        
        // print object address
        {
            char buf[8];
            Text offset_text = hex_str(buf, object_offset);
            add_text(ctx, ctx->font_small, &text_v, offset_text, ctx->colour_mid_d);
        }
    }
    
    bool children_shown = *scroll_left <= 0;

    U32 flags = 0;
    
    if (shown)
        flags |= run_button(ctx, &row_v);
    
    if (opened && children_shown) {
        UIR_Rect line_v = {
            .x0 = row_v.x0,
            .y0 = row_v.y1 + 1.f,
            .x1 = row_v.x0 + 2.f,
            .y1 = v->y0,
        };
        
        UIR_Rect line_click_v = { line_v.x0 - 1, line_v.y0, line_v.x1 + 3, line_v.y1 };
        flags |= run_button(ctx, &line_click_v);

        ctx->drawcmds[ctx->drawcmd_count++] = (UIR_DrawCmd) { .shape = {
            .type = UIR_DRAW_SHAPE_RECT,
            .rect = line_v,
            .fill_colour = (flags & Button_Hovered) ? ctx->colour_mid_l : ctx->colour_mid_d,
            .corner_radius = 0,
        }};
    }

    if (flags & Button_Pressed) {
        set_selected_object(dat, object_offset, Obj_None);

        // if used the line to close this object, scroll up to object
        if (!shown && children_shown)
            dat->tree_scroll -= local_scroll;
        
        if (child_count) {
            for (U32 i = 0; i < dat->file.object_count; ++i) {
                if (dat->file.objects[i] == object_offset) {
                    dat->object_open_packed[i / 32] ^= 1u << (i % 32);
                    break;
                }
            }
        }
    }
}

static void run_open_dats(Ctx *ctx, UIR_Rect *v) {
    Dat *dat = &open_dats[0]; // TEMP
    
    // Path name
    {
        UIR_Rect name_v = rect_split_u(v, 50.f, PAD_IN);
        Text name = get_filename(dat->load_path);
        add_text_c(ctx, ctx->font_large, &name_v, name, ctx->colour_fg);
    }
    
    // Object tree
    UIR_Rect obj_tree_v = rect_split_l(v, 300.f, PAD_IN);
    add_bg_rect(ctx, &obj_tree_v);
    
    if (rect_contains_mouse(ctx, &obj_tree_v)) {
        dat->tree_scroll -= ctx->mouse_scroll * 2;
        if (dat->tree_scroll < 0) dat->tree_scroll = 0;
    }

    {
        UIR_Rect label_v = rect_split_u(&obj_tree_v, 50.f, PAD_IN);
        add_text_c(ctx, ctx->font_large, &label_v, TEXT("Object Tree"), ctx->colour_fg);
        
        F32 tree_scroll = dat->tree_scroll;

        for (U32 root_i = 0; root_i < dat->file.root_count; ++root_i) {
            UIR_Rect name_v = rect_split_u(&obj_tree_v, 40.f, PAD_IN);
            DatRootInfo *root_info = &dat->file.root_info[root_i];
            char *root_name_cstr = dat->file.symbols + root_info->symbol_offset;
            Text root_name = { root_name_cstr, (size_t)strlen(root_name_cstr) };
            add_text(ctx, ctx->font_small, &name_v, root_name, ctx->colour_fg);
            
            add_object(ctx, &obj_tree_v, dat, &tree_scroll, 0xFFFFFFFF, root_info->data_offset);
        }
    }
}

static void run_dat_hexedit(Ctx *ctx, UIR_Rect *v) {
    Dat *dat = &open_dats[0]; // TEMP
    
    UIR_Rect hex_v = rect_split_l(v, 560.f, PAD_IN);
    add_bg_rect(ctx, &hex_v);

    DatSlice object_slice;
    {
        DAT_RET ret = dat_obj_location(&dat->file, dat->selected_object_offset, &object_slice);
        if (ret != DAT_SUCCESS)
            return;
    }
    
    if (rect_contains_mouse(ctx, &hex_v))
        dat->hexedit_scroll -= ctx->mouse_scroll;
    if (dat->hexedit_scroll < 0)
        dat->hexedit_scroll = 0;
    if (dat->hexedit_scroll > object_slice.size / 0x20)
        dat->hexedit_scroll = (F32)(object_slice.size / 0x20);
    U32 object_offset = (U32)dat->hexedit_scroll * 0x20;

    UIR_Rect label_v = rect_split_u(&hex_v, 50.f, PAD_IN);
    add_text_c(ctx, ctx->font_large, &label_v, TEXT("Object Hex"), ctx->colour_fg);
        
    F32 row_h = 20;
    F32 col_w = 22;
    F32 col_sep = 2;
    F32 row_idx_w = 60;
    F32 data_w = 380;
    F32 hover_w = 80;
    U8 hover_alpha = 20;
    
    hex_v.x1 = hex_v.x0 + col_w * 16.f + col_sep * 3.f + PAD_IN * 18.f;
    
    // draw hex column idx
    {
        UIR_Rect row_v = rect_split_u(&hex_v, row_h, PAD_IN);
        rect_split_l(&row_v, row_idx_w, PAD_IN);
        const char *hexdigit_cols = "000102030405060708090A0B0C0D0E0F";
        for (U32 i = 0; i < 4; ++i) {
            for (U32 j = 0; j < 4; ++j) {
                UIR_Rect byte_v = rect_split_l(&row_v, col_w, 0);
                Text byte_text = { hexdigit_cols, 2 };
                add_text(ctx, ctx->font_small, &byte_v, byte_text, ctx->colour_fg);
                hexdigit_cols += 2;
            }
            rect_split_l(&row_v, col_sep, 0);
        }
    }
    
    // draw hex column separator line
    {
        UIR_Rect line_v = rect_split_u(&hex_v, 2.f, PAD_IN);
        rect_split_l(&line_v, row_idx_w, PAD_IN);
        ctx->drawcmds[ctx->drawcmd_count++] = (UIR_DrawCmd) { .shape = {
            .type = UIR_DRAW_SHAPE_RECT,
            .rect = line_v,
            .fill_colour = ctx->colour_mid_d,
        }};
    }
    
    // draw hex row idx
    {
        UIR_Rect row_idx_v = rect_split_l(&hex_v, row_idx_w, PAD_IN);
        row_idx_v.x0 += PAD_IN;

        // draw hex row separator line
        {
            UIR_Rect line_v = rect_split_r(&row_idx_v, 2.f, PAD_IN);
            ctx->drawcmds[ctx->drawcmd_count++] = (UIR_DrawCmd) { .shape = {
                .type = UIR_DRAW_SHAPE_RECT,
                .rect = line_v,
                .fill_colour = ctx->colour_mid_d,
            }};
        }
    
        char address[6];
        address[5] = '0';

        Text addr_text = { address, sizeof(address) };
        U32 rows = (object_slice.size - (U32)dat->hexedit_scroll * 0x20 + 15) / 16;
        U32 row_offset = object_offset;

        for (U32 i = 0; i < rows; ++i) {
            if (row_idx_v.y0 > row_idx_v.y1) break;
        
            UIR_Rect row_v = rect_split_u(&row_idx_v, row_h, 0);
            for (U32 j = 0; j < 5; ++j)
                address[j] = hexdigit[(row_offset >> (20 - j*4)) & 0xF];
            add_text(ctx, ctx->font_small, &row_v, addr_text, ctx->colour_fg);
            row_offset += 0x10;
        }
    }
    
    // draw hex data
    U32 hovered_offset = 0xFFFFFFFF;
    UIR_Rect hovered_byte_v;
    U32 data_offset = object_slice.offset + object_offset;
    U32 data_end_offset = object_slice.offset + object_slice.size;
    {
        UIR_Rect data_v = rect_split_l(&hex_v, data_w, 0);
        for (;;) {
            if (data_v.y0 > data_v.y1) break;
            if (data_offset >= data_end_offset) break;
        
            UIR_Rect row_v = rect_split_u(&data_v, row_h, 0);
    
            // draw row
            for (U32 i = 0; i < 4; ++i) {
                for (U32 j = 0; j < 4; ++j) {
                    if (data_offset >= data_end_offset)
                        goto end_write_data;
    
                    U8 byte = dat->file.data[data_offset];
                    char byte_str[2] = { hexdigit[byte / 16], hexdigit[byte % 16] };
                    Text byte_text = { byte_str, sizeof(byte_str) };
        
                    UIR_Rect byte_v = rect_split_l(&row_v, col_w, 0);

                    UIR_Rect hover_v = byte_v;
                    hover_v.x0 -= 3;
                    hover_v.y0 += 4;
                    hover_v.x1 -= 3;
                    hover_v.y1 += 4;
                    if (rect_contains_mouse(ctx, &hover_v)) {
                        hovered_offset = data_offset;
                        hovered_byte_v = hover_v;
                    }

                    RGBA colour = byte == 0 ? ctx->colour_mid_d : ctx->colour_fg;
                    add_text(ctx, ctx->font_small, &byte_v, byte_text, colour);

                    data_offset++;
                }
                rect_split_l(&row_v, col_sep, 0);
            }
        }
    }
    
    end_write_data:
    
    if (hovered_offset != 0xFFFFFFFF) {
        char buf[32];

        UIR_Rect hover_v = rect_split_l(&hex_v, hover_w, PAD_IN);
        U32 hovered_offset_t4 = hovered_offset & (U32)(~3u);
        U32 hovered_offset_t2 = hovered_offset & (U32)(~1u);
        
        // check if hovering a pointer to another object
        bool hovering_ptr = false;
        if (hovered_offset_t4 + 4 <= data_end_offset) {
            DatRef hovered_obj;
            DAT_RET ret = dat_obj_read_ref(&dat->file, hovered_offset_t4, &hovered_obj);
            if (ret == DAT_SUCCESS) {
                uint32_t reloc_idx = dat_file_reloc_idx(&dat->file, hovered_obj);
                if (reloc_idx < dat->file.reloc_count && dat->file.reloc_targets[reloc_idx] == hovered_obj) {
                    hovering_ptr = true;
                }
            }
        }
        
        RGBA text_colour = ctx->colour_fg;
        if (hovering_ptr) {
            RGBA hover_colour = { hover_alpha, 0, 0, hover_alpha };
            UIR_blend(&text_colour, hover_colour, 0xff);
            
            UIR_Rect row_v = rect_split_u(&hover_v, row_h, PAD_IN);
            add_text(ctx, ctx->font_small, &row_v, TEXT("Pointer"), text_colour);
            
            UIR_Rect hovered_u32_v = hovered_byte_v;
            hovered_u32_v.x0 -= col_w * (F32)(hovered_offset - hovered_offset_t4);
            hovered_u32_v.x1 += col_w * (F32)(hovered_offset_t4 + 3 - hovered_offset);
            ctx->drawcmds[ctx->drawcmd_count++] = (UIR_DrawCmd) { .shape = {
                .type = UIR_DRAW_SHAPE_RECT,
                .rect = hovered_u32_v,
                .fill_colour = hover_colour,
                .corner_radius = 5,
            }};
        } else {
            if (hovered_offset_t4 + 4 <= data_end_offset) {
                union { U32 u32; I32 i32; F32 f32; } pun;
                memcpy(&pun.u32, &dat->file.data[hovered_offset_t4], 4);
                pun.u32 = dat_be32u(pun.u32);
    
                RGBA hover_colour = { hover_alpha, 0, 0, hover_alpha };
                UIR_blend(&text_colour, hover_colour, 0xff);
                
                UIR_Rect row_v = rect_split_u(&hover_v, row_h, PAD_IN);
                add_text(ctx, ctx->font_small, &row_v, TEXT("F32: "), text_colour);
                add_text(ctx, ctx->font_small, &row_v, f32_str(buf, pun.f32, 4), text_colour);
                
                row_v = rect_split_u(&hover_v, row_h, PAD_IN);
                add_text(ctx, ctx->font_small, &row_v, TEXT("U32: "), text_colour);
                add_text(ctx, ctx->font_small, &row_v, u32_str(buf, pun.u32), text_colour);
    
                row_v = rect_split_u(&hover_v, row_h, PAD_IN);
                add_text(ctx, ctx->font_small, &row_v, TEXT("I32: "), text_colour);
                add_text(ctx, ctx->font_small, &row_v, i32_str(buf, pun.i32), text_colour);
    
                UIR_Rect hovered_u32_v = hovered_byte_v;
                hovered_u32_v.x0 -= col_w * (F32)(hovered_offset - hovered_offset_t4);
                hovered_u32_v.x1 += col_w * (F32)(hovered_offset_t4 + 3 - hovered_offset);
                ctx->drawcmds[ctx->drawcmd_count++] = (UIR_DrawCmd) { .shape = {
                    .type = UIR_DRAW_SHAPE_RECT,
                    .rect = hovered_u32_v,
                    .fill_colour = hover_colour,
                    .corner_radius = 5,
                }};
            }
            
            if (hovered_offset_t2 + 2 <= data_end_offset) {
                union { U16 u16; I16 i16; } pun;
                memcpy(&pun.u16, &dat->file.data[hovered_offset_t2], 2);
                pun.u16 = dat_be16u(pun.u16);
    
                RGBA hover_colour = { 0, hover_alpha, 0, hover_alpha };
                UIR_blend(&text_colour, hover_colour, 0xff);
                
                UIR_Rect row_v = rect_split_u(&hover_v, row_h, PAD_IN);
                add_text(ctx, ctx->font_small, &row_v, TEXT("U16: "), text_colour);
                add_text(ctx, ctx->font_small, &row_v, u32_str(buf, (U32)pun.u16), text_colour);
    
                row_v = rect_split_u(&hover_v, row_h, PAD_IN);
                add_text(ctx, ctx->font_small, &row_v, TEXT("I16: "), text_colour);
                add_text(ctx, ctx->font_small, &row_v, i32_str(buf, (I32)pun.i16), text_colour);
                
                UIR_Rect hovered_u16_v = hovered_byte_v;
                hovered_u16_v.x0 -= col_w * (F32)(hovered_offset - hovered_offset_t2);
                hovered_u16_v.x1 += col_w * (F32)(hovered_offset_t2 + 1 - hovered_offset);
                ctx->drawcmds[ctx->drawcmd_count++] = (UIR_DrawCmd) { .shape = {
                    .type = UIR_DRAW_SHAPE_RECT,
                    .rect = hovered_u16_v,
                    .fill_colour = hover_colour,
                    .corner_radius = 5,
                }};
            }
            
            {
                union { U8 u8; I8 i8; } pun;
                pun.u8 = dat->file.data[hovered_offset];
    
                RGBA hover_colour = { 0, hover_alpha, hover_alpha, hover_alpha };
                UIR_blend(&text_colour, hover_colour, 0xff);
                
                UIR_Rect row_v = rect_split_u(&hover_v, row_h, PAD_IN);
                add_text(ctx, ctx->font_small, &row_v, TEXT("U8: "), text_colour);
                add_text(ctx, ctx->font_small, &row_v, u32_str(buf, (U32)pun.u8), text_colour);
    
                row_v = rect_split_u(&hover_v, row_h, PAD_IN);
                add_text(ctx, ctx->font_small, &row_v, TEXT("I8: "), text_colour);
                add_text(ctx, ctx->font_small, &row_v, i32_str(buf, (I32)pun.i8), text_colour);
                
                row_v = rect_split_u(&hover_v, row_h, PAD_IN);
                add_text(ctx, ctx->font_small, &row_v, TEXT("Bin: "), text_colour);
                for (U32 i = 0; i < 8; ++i) buf[i] = '0' + ((pun.u8 >> (7 - i)) & 1);
                add_text(ctx, ctx->font_small, &row_v, (Text) {buf, 8}, text_colour);
                
                ctx->drawcmds[ctx->drawcmd_count++] = (UIR_DrawCmd) { .shape = {
                    .type = UIR_DRAW_SHAPE_RECT,
                    .rect = hovered_byte_v,
                    .fill_colour = hover_colour,
                    .corner_radius = 5,
                }};
            }
            
            {
                U32 ascii_len = 0;
                for (;;) {
                    U8 c = dat->file.data[hovered_offset + ascii_len];
                    if (c == 0) break;
                    if (
                        hovered_offset + ascii_len >= data_end_offset
                        || c < ' '
                        || c > '~'
                    ) {
                        ascii_len = 0;
                        break;
                    }
                    ascii_len++;
                    if (ascii_len == 32) break;
                }
                
                if (ascii_len) {
                    UIR_Rect row_v = rect_split_u(&hover_v, row_h, PAD_IN);
                    add_text(ctx, ctx->font_small, &row_v, TEXT("Text: "), ctx->colour_fg);
                    char *ascii = (char*)&dat->file.data[hovered_offset];
                    add_text(ctx, ctx->font_small, &row_v, (Text) {ascii, ascii_len}, ctx->colour_fg);
                }
            }
        }
    }
}

static void mod_header(Ctx *ctx, UIR_Rect *v, Text text) {
    UIR_Rect header_v = rect_split_u(v, 50.f, PAD_IN);
    add_text_c(ctx, ctx->font_large, &header_v, text, ctx->colour_fg);
}

static void mod_goto_subobject(Ctx *ctx, UIR_Rect *v, Dat *dat, Text text, U32 offset, ObjKind kind) {
    UIR_Rect button_v = rect_split_u(v, 20, PAD_IN);
    button_v = rect_centre_v(&button_v, 300);
    if (add_text_button(ctx, &button_v, text) & Button_Pressed) {
        DatRef new_object_offset;
        DAT_RET ret = dat_obj_read_ref(&dat->file, dat->selected_object_offset + offset, &new_object_offset);
        if (ret == DAT_SUCCESS)
            set_selected_object(dat, new_object_offset, kind);
    }
}

typedef enum FieldType {
    Field_F32,
    Field_I32,

    Field_Count,
} FieldType;

static F32 alter_field_size = 70.f;

static void alter_field_f32(Ctx *ctx, UIR_Rect *v, Dat *dat, Text text, DatRef offset) {
    F32 n;
    dat_obj_read_f32(&dat->file, offset, &n);
    UIR_Rect mod_v = rect_split_l(v, alter_field_size, PAD_IN);
    char buf[32];
    Text num_text = f32_str(buf, n, 6);
    if (run_text_input(ctx, &mod_v, hash_ptr(text.ptr), num_text)) {
        F32 new_n = str_f32(ctx->focus_data.text_input.buf, ctx->focus_data.text_input.len);
        dat_obj_write_f32(&dat->file, offset, new_n);
    }
    v->x0 += PAD_IN;
    v->y1 -= 4;
    add_text(ctx, ctx->font_small, v, text, ctx->colour_fg);
}

static void alter_field_i32(Ctx *ctx, UIR_Rect *v, Dat *dat, Text text, U32 offset) {
    I32 n;
    dat_obj_read_i32(&dat->file, offset, &n);
    UIR_Rect mod_v = rect_split_l(v, alter_field_size, PAD_IN);
    char buf[32];
    Text num_text = i32_str(buf, n);
    if (run_text_input(ctx, &mod_v, hash_ptr(text.ptr), num_text)) {
        I32 new_n = str_i32(ctx->focus_data.text_input.buf, ctx->focus_data.text_input.len);
        dat_obj_write_i32(&dat->file, offset, new_n);
    }
    v->x0 += PAD_IN;
    v->y1 -= 4;
    add_text(ctx, ctx->font_small, v, text, ctx->colour_fg);
}

typedef void (*AlterFn)(Ctx *, UIR_Rect *, Dat *, Text, U32);
static AlterFn alter_field_fn_lookup[Field_Count] = {
    alter_field_f32,
    alter_field_i32,
};

typedef struct ObjField {
    U32 offset;
    FieldType type;
    Text name;
} ObjField;

static void mod_obj_layout(Ctx *ctx, UIR_Rect *v, Dat *dat, DatSlice object, ObjField *layout, size_t count) {
    size_t scroll = (size_t)dat->modify_scroll;
    if (scroll > count) {
        scroll = count;
        dat->modify_scroll = (F32)scroll;
    }

    for (size_t i = scroll; i < count; ++i) {
        if (v->y0 > v->y1) break;
        UIR_Rect row_v = rect_split_u(v, 20.f, PAD_IN);
        AlterFn fn = alter_field_fn_lookup[layout[i].type];
        fn(ctx, &row_v, dat, layout[i].name, object.offset + layout[i].offset);
    }
}

#define FIELD(offset, type, name) { offset, type, { name, sizeof(name)-1 } }

static ObjField ObjField_FighterCommonAttributes[] = {
    FIELD(0x00, Field_F32, "Walk initial speed"                                   ),
    FIELD(0x04, Field_F32, "Walk acceleration"                                    ),
    FIELD(0x08, Field_F32, "Walk max speed"                                       ),
    FIELD(0x0C, Field_F32, "Walk animation speed"                                 ),
    FIELD(0x10, Field_F32, "Walk mid point"                                       ),
    FIELD(0x14, Field_F32, "Walk fast speed"                                      ),
    FIELD(0x18, Field_F32, "Friction"                                             ),
    FIELD(0x1C, Field_F32, "Dash initial speed"                                   ),
    FIELD(0x20, Field_F32, "Stop turn initial speed 1"                            ),
    FIELD(0x24, Field_F32, "Stop turn initial speed 2"                            ),
    FIELD(0x28, Field_F32, "Run initial speed"                                    ),
    FIELD(0x2C, Field_F32, "Run animation speed"                                  ),
    FIELD(0x30, Field_F32, "Dash lockout direction"                               ),
    FIELD(0x34, Field_F32, "Dash duration"                                        ),
    FIELD(0x38, Field_F32, "Jump squat"                                           ),
    FIELD(0x3C, Field_F32, "Jump initial horizontal speed"                        ),
    FIELD(0x40, Field_F32, "Fullhop initial vertical speed"                       ),
    FIELD(0x44, Field_F32, "Jump retained ground momentum factor"                 ),
    FIELD(0x48, Field_F32, "Jump max initial horizontal speed"                    ),
    FIELD(0x4C, Field_F32, "Shorthop initial vertical speed"                      ),
    FIELD(0x50, Field_F32, "Double jump horizontal speed factor"                  ),
    FIELD(0x54, Field_F32, "Double jump vertical speed factor"                    ),
    FIELD(0x58, Field_I32, "Jump count"                                           ),
    FIELD(0x5C, Field_F32, "Fall gravity"                                         ),
    FIELD(0x60, Field_F32, "Fall max downwards speed"                             ),
    FIELD(0x64, Field_F32, "Drift adjustable acceleration"                        ),
    FIELD(0x68, Field_F32, "Drift base acceleration"                              ),
    FIELD(0x6C, Field_F32, "Drift max speed"                                      ),
    FIELD(0x70, Field_F32, "Drift friction"                                       ),
    FIELD(0x74, Field_F32, "Fastfall downwards speed"                             ),
    FIELD(0x78, Field_F32, "Max air horizontal speed"                             ),
    FIELD(0x7C, Field_F32, "Jab 2 input window"                                   ),
    FIELD(0x80, Field_F32, "Jab 3 input window"                                   ),
    FIELD(0x84, Field_F32, "Turn frames until direction change"                   ),
    FIELD(0x88, Field_F32, "Weight"                                               ),
    FIELD(0x8C, Field_F32, "Model scale"                                          ),
    FIELD(0x90, Field_F32, "Shield max size"                                      ),
    FIELD(0x94, Field_F32, "Shield break vertical speed"                          ),
    FIELD(0x98, Field_I32, "Jab rapid input window"                               ),
    FIELD(0x9C, Field_F32, "Clank animation speed factor"                         ),
    FIELD(0xA0, Field_I32, "Disable rng water sprinkles on-hit gfx"               ),
    FIELD(0xA4, Field_I32, "Unknown xA4"                                          ),
    FIELD(0xA8, Field_F32, "Ledge jump horizontal speed"                          ),
    FIELD(0xAC, Field_F32, "Ledge jump vertical speed"                            ),
    FIELD(0xB0, Field_F32, "Item throw speed factor"                              ),
    FIELD(0xB4, Field_F32, "Item damage factor"                                   ),
    FIELD(0xB8, Field_F32, "Side B retained momentum factor"                      ),
    FIELD(0xBC, Field_F32, "Yoshi Egg Size"                                       ),
    FIELD(0xC0, Field_F32, "Yoshi Egg Hurtbox Z1"                                 ),
    FIELD(0xC4, Field_F32, "Yoshi Egg Hurtbox Y1"                                 ),
    FIELD(0xC8, Field_F32, "Yoshi Egg Hurtbox X1"                                 ),
    FIELD(0xCC, Field_F32, "Yoshi Egg Hurtbox Z2"                                 ),
    FIELD(0xD0, Field_F32, "Yoshi Egg Hurtbox Y2"                                 ),
    FIELD(0xD4, Field_F32, "Yoshi Egg Hurtbox X2"                                 ),
    FIELD(0xD8, Field_F32, "Yoshi Egg Hurtbox Size"                               ),
    FIELD(0xDC, Field_F32, "Kirby Spit Star Size"                                 ),
    FIELD(0xE0, Field_F32, "Kirby Spit Star Damage"                               ),
    FIELD(0xE4, Field_F32, "Normal landing lag"                                   ),
    FIELD(0xE8, Field_F32, "NAir landing lag"                                     ),
    FIELD(0xEC, Field_F32, "FAir landing lag"                                     ),
    FIELD(0xF0, Field_F32, "BAir landing lag"                                     ),
    FIELD(0xF4, Field_F32, "UAir landing lag"                                     ),
    FIELD(0xF8, Field_F32, "DAir landing lag"                                     ),
    FIELD(0xFC, Field_F32, "Nametag height"                                       ),
    FIELD(0x100, Field_F32, "Walltech X offset"                                    ),
    FIELD(0x104, Field_F32, "Walljump horizontal speed"                            ),
    FIELD(0x108, Field_F32, "Walljump vertical speed"                              ),
    FIELD(0x10C, Field_F32, "Ceiling Tech horizontal speed"                        ),
    FIELD(0x110, Field_F32, "Entry platform size"                                  ),
    FIELD(0x114, Field_F32, "Bunny hood left X"                                    ),
    FIELD(0x118, Field_F32, "Bunny hood left Y"                                    ),
    FIELD(0x11C, Field_F32, "Bunny hood left Z"                                    ),
    FIELD(0x120, Field_F32, "Bunny hood right X"                                   ),
    FIELD(0x124, Field_F32, "Bunny hood right Y"                                   ),
    FIELD(0x128, Field_F32, "Bunny hood right Z"                                   ),
    FIELD(0x12C, Field_F32, "Bunny hood size"                                      ),
    FIELD(0x130, Field_F32, "Flower X"                                             ),
    FIELD(0x134, Field_F32, "Flower Y"                                             ),
    FIELD(0x138, Field_F32, "Flower Z"                                             ),
    FIELD(0x13C, Field_F32, "Flower size"                                          ),
    FIELD(0x140, Field_F32, "Screw attack KB"                                      ),
    FIELD(0x144, Field_F32, "Screw attack size"                                    ),

    // You need to have at least this speed into the wall to allow a walljump.
    // I believe you can lose speed after and still walljump, you just need to hit this condition at some point. Weird.
    FIELD(0x148, Field_F32, "Walljump min horizontal speed into wall"              ),
    FIELD(0x14C, Field_F32, "Freezie frozen size"                                  ),
    FIELD(0x150, Field_F32, "Freezie frozen X offset"                              ),
    FIELD(0x154, Field_F32, "Freezie frozen Y speed"                               ),
    FIELD(0x158, Field_F32, "Freezie escape Y speed"                               ),
    FIELD(0x15C, Field_F32, "Freezie escape max X speed"                           ),
    FIELD(0x160, Field_F32, "Respawn platform size"                                ),
    FIELD(0x164, Field_F32, "Warp start hitbox size"                               ),
    FIELD(0x168, Field_F32, "Unk 0x168"                                            ),
    FIELD(0x16C, Field_I32, "Camera zoom target bone"                              ),
    FIELD(0x170, Field_F32, "Magnified X Sway"                                     ),
    FIELD(0x174, Field_F32, "Magnified Y Sway"                                     ),
    FIELD(0x178, Field_F32, "Magnified Z Sway"                                     ),
    FIELD(0x17C, Field_F32, "Footstool Y offset"                                   ),
    
    // TODO: turn into flags
    FIELD(0x180, Field_I32, "Weight independent throw flags"                       ),
};

static void run_dat_modify_FighterData(Ctx *ctx, UIR_Rect *v, Dat *dat, DatSlice object) {
    (void)object;
    mod_header(ctx, v, TEXT("Fighter Data"));
    mod_goto_subobject(ctx, v, dat, TEXT("Common Attributes"), 0x00, Obj_FighterCommonAttributes);
}

static void run_dat_modify_FighterCommonAttributes(Ctx *ctx, UIR_Rect *v, Dat *dat, DatSlice object) {
    (void)object;
    (void)dat;
    mod_header(ctx, v, TEXT("Common Fighter Attributes"));
    mod_obj_layout(ctx, v, dat, object, ObjField_FighterCommonAttributes, countof(ObjField_FighterCommonAttributes));
}

static void run_dat_modify(Ctx *ctx, UIR_Rect *v) {
    Dat *dat = &open_dats[0]; // TEMP
    
    if (rect_contains_mouse(ctx, v)) {
        dat->modify_scroll -= ctx->mouse_scroll * 2;
        if (dat->modify_scroll < 0) dat->modify_scroll = 0;
    }
    
    UIR_Rect mod_v = *v;
    add_bg_rect(ctx, &mod_v);

    DatSlice object;
    DAT_RET ret = dat_obj_location(&dat->file, dat->selected_object_offset, &object);
    if (ret != DAT_SUCCESS)
        return;
    
    // TEMP
    if (object.size == 0x6C)
        dat->selected_object_kind = Obj_FighterData;

    switch (dat->selected_object_kind) {
        case Obj_None: break;
        case Obj_FighterData: run_dat_modify_FighterData(ctx, &mod_v, dat, object); break;
        case Obj_FighterCommonAttributes: run_dat_modify_FighterCommonAttributes(ctx, &mod_v, dat, object); break;
    }
}

static void init_char_modder(Ctx *ctx) {
    (void)ctx;
    open_dat_path("/home/alex/melee/mex-mods/monkey2/balance/PlFe_bl.dat"); // TEMP
}

static void run_char_modder(Ctx *ctx) {
    UIR_Rect v = { 0, 0, ctx->window_w, ctx->window_h };
    if (open_dat_count == 0)
        run_no_open_dats(ctx, &v);
    else {
        run_open_dats(ctx, &v);
        run_dat_hexedit(ctx, &v);
        run_dat_modify(ctx, &v);
    }
}

// ---------------------------
// Platform stuff

extern unsigned char font_ttf[];

static unsigned char font_bitmap[FONT_BITMAP_SIZE * FONT_BITMAP_SIZE];
static stbtt_packedchar font_chardata_large[128];
static stbtt_packedchar font_chardata_small[128];
static U8 surface_buffer[20 << 20];
static U8 uir_memory[20 << 20];
static UIR_DrawCmd drawcmds[1 << 20];
static Ctx ctx_struct;

#define INIT_WINDOW_WIDTH 1280
#define INIT_WINDOW_HEIGHT 720

int main(void) {
    F32 f = 1.4f;
    char buf[32];
    f32_str(buf, f, 6);

    // ---------------------------
    // Load fonts
    {
        stbtt_pack_context ctx;
        static stbtt_pack_range pack_ranges[] = {
            {
                .font_size = 32.f,
                .num_chars = 128,
                .chardata_for_range = font_chardata_large,
            },
            {
                .font_size = 16.f,
                .num_chars = 128,
                .chardata_for_range = font_chardata_small,
            },
        };
        
        stbtt_PackBegin(&ctx, font_bitmap, FONT_BITMAP_SIZE, FONT_BITMAP_SIZE, FONT_BITMAP_SIZE, 1, NULL);
        stbtt_PackFontRanges(&ctx, font_ttf, 0, pack_ranges, countof(pack_ranges));
        stbtt_PackEnd(&ctx);
    }
    
    // ---------------------------
    // Create ctx

    ctx_struct = (Ctx) {
        .drawcmds = drawcmds,
        .running = true,
        .cursor_icon = RGFW_mouseNormal,
        .cursor_icon_prev = RGFW_mouseNormal,

        .window_w = INIT_WINDOW_WIDTH,
        .window_h = INIT_WINDOW_HEIGHT,

        .font_bitmap = font_bitmap,
        .font_large = font_chardata_large,
        .font_small = font_chardata_small,
        
        .colour_bg      = { 0x28, 0x2a, 0x2e, 0xff },
        .colour_bg_l    = { 0x2c, 0x2e, 0x32, 0xff },
        .colour_mid_d   = { 0x42, 0x46, 0x4d, 0xff },
        .colour_mid_l   = { 0x96, 0x98, 0x96, 0xff },
        .colour_fg      = { 0xd5, 0xd8, 0xd6, 0xff },
        .colour_red     = { 0xcc, 0x66, 0x66, 0xff },
        .colour_yellow  = { 0xf0, 0xc6, 0x74, 0xff },
        .colour_green   = { 0xb5, 0xbd, 0x68, 0xff },
        .colour_blue    = { 0x81, 0xa2, 0xbe, 0xff },
    };
    Ctx *ctx = &ctx_struct;
    
    // ---------------------------
    // Create window
    
    ctx->win = RGFW_createWindow("SSBM Character Modder", 0, 0, (int)ctx->window_w, (int)ctx->window_h, 0);
    ctx->mon = RGFW_window_getMonitor(ctx->win);

    #ifdef RGFW_WAYLAND
        ctx->mon.mode.w = (int)ctx->window_w;
        ctx->mon.mode.h = (int)ctx->window_h;
    #endif

    ctx->surface = RGFW_createSurface(surface_buffer, ctx->mon.mode.w, ctx->mon.mode.h, RGFW_formatRGBA8);
    ctx->surface_buffer = surface_buffer;

    // ---------------------------
    // Create UIR
    
    ctx->uir = UIR_new(INIT_WINDOW_WIDTH, INIT_WINDOW_HEIGHT, uir_memory, sizeof(uir_memory));
    if (ctx->uir == NULL || ctx->uir->error_flags) {
        printf("failed to create uir\n");
        exit(1);
    }
    ctx->uir->clear_colour = ctx->colour_bg;

    // ---------------------------
    // Run event loop
    
    init_char_modder(ctx);

    RGFW_event event;
    while (ctx->running) {
        ctx->mouse_pressed = 0;
        ctx->mouse_scroll = 0;
        ctx->key_pressed = 0;
        ctx->raw_key_press_count = 0;
        ctx->drawcmd_count = 0;

        bool blit = false;
        while (RGFW_window_checkEvent(ctx->win, &event)) {
            if (event.type == RGFW_quit) {
                ctx->running = false;
            } else if (event.type == RGFW_windowRefresh) {
                blit = true;
            } else if (event.type == RGFW_windowMoved) {
                blit = true;
            } else if (event.type == RGFW_keyPressed) {
                U8 flag_idx = keymap[event.key.value];
                ctx->key_pressed |= 1ull << flag_idx;
                ctx->key_down |= 1ull << flag_idx;
                if (ctx->raw_key_press_count < countof(ctx->raw_key_presses))
                    ctx->raw_key_presses[ctx->raw_key_press_count++] = event.key.value;
            } else if (event.type == RGFW_keyReleased) {
                U8 flag_idx = keymap[event.key.value];
                ctx->key_down &= ~(1ull << flag_idx);
            } else if (event.type == RGFW_mouseButtonPressed) {
                ctx->mouse_down |= 1u << event.button.value;
                ctx->mouse_pressed |= 1u << event.button.value;
            } else if (event.type == RGFW_mouseButtonReleased) {
                ctx->mouse_down &= ~(1u << event.button.value);
            } else if (event.type == RGFW_mouseScroll) {
                ctx->mouse_scroll = event.scroll.y;
            } else if (event.type == RGFW_mousePosChanged) {
                ctx->mouse_x = (F32)event.mouse.x;
                ctx->mouse_y = (F32)event.mouse.y;
            } else if (event.type == RGFW_windowResized) {
                I32 w, h;
                RGFW_window_getSize(event.common.win, &w, &h);
                ctx->window_w = (F32)w;
                ctx->window_h = (F32)h;
                UIR_resize(ctx->uir, (U32)w, (U32)h);
                blit = true;
            }
        }
        
        // Timer r = timer_start();
        run_char_modder(ctx);
        // timer_elapsed(&r, "update");
        
        // if mouse press was unhandled, unfocus
        if (ctx->mouse_pressed & MouseButton_L)
            ctx->focus_hash = 0;

        // Timer t = timer_start();
        U32 redrawn = UIR_draw(ctx->uir, ctx->drawcmds, ctx->drawcmd_count);
        
        if (redrawn) {
            // timer_elapsed(&t, "redraw");
            UIR_write_buffer_rgba(ctx->uir, ctx->surface_buffer, (U32)ctx->mon.mode.w * 4);
            blit = true;
        }
        
        if (blit)
            RGFW_window_blitSurface(ctx->win, ctx->surface);
        
        // Set cursor icon if changed
        if (ctx->cursor_icon != ctx->cursor_icon_prev) {
            ctx->cursor_icon_prev = ctx->cursor_icon;
            RGFW_window_setMouseStandard(ctx->win, ctx->cursor_icon);
        }
        ctx->cursor_icon = RGFW_mouseNormal;

        usleep(8000);
    }

    return 0;
}
