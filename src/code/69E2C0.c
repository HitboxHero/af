#include "global.h"
#include "gfx.h"
#include "game.h"
#include "m_malloc.h"
#include "libu64/gfxprint.h"
#include "color.h"
#include "69E2C0.h"

#define DEBUG_MODE_PRINT_BUF_COUNT 6
#define DEBUG_MODE_PRINT2_BUF_COUNT 80
#define DEBUG_MODE_PRINT_FLAG 1
#define DEBUG_MODE_PRINT2_FLAG 2

typedef struct {
    u8 color;
    u8 msg[11];
} DebugPrintBuffer;

typedef struct {
    u8 x;
    u8 y;
    u8 color;
    u8 msg[41];
} DebugPrint2Buffer;

extern s32 D_80104810_jp;
extern DebugPrintBuffer D_80104814_jp[DEBUG_MODE_PRINT_BUF_COUNT];
extern s16 D_8010487C_jp;
extern Color_RGBA8 D_80104880_jp[8];
#define debug_print2_colors D_80104880_jp
extern DebugPrint2Buffer B_80138E70_jp[DEBUG_MODE_PRINT2_BUF_COUNT];
extern const char RO_STR_80116834_jp[];

#define debug_print_flg D_80104810_jp
#define debug_print_buffer D_80104814_jp
#define debug_print2_count D_8010487C_jp
#define debug_print2_buffer B_80138E70_jp


void Debug_Print_reset(void) {
    debug_print_flg = 0;
}
void func_8007A630_jp(s32 index, s32 color, u8* src) {
    DebugPrintBuffer* buf = &debug_print_buffer[index];
    u8* dst = buf->msg;
    debug_print_flg |= DEBUG_MODE_PRINT_FLAG;
    buf->color = color;
    do {
        *dst++ = *src;
    } while (*src++ != 0);
}
extern Color_RGBA8 D_8010485C_jp[8];
extern const char RO_STR_80116830_jp[];
void Debug_Print_output(gfxprint* print) {
    DebugPrintBuffer* buf = debug_print_buffer;
    s32 y;
    for (y = 20; y < 26; buf++) {
        Color_RGBA8* color;
        gfxprint_locate8x8(print, 26, y);
        color = &D_8010485C_jp[buf->color];
        gfxprint_color(print, color->r, color->g, color->b, color->a);
        gfxprint_printf(print, RO_STR_80116830_jp, buf->msg);
        y++;
        buf->msg[0] = 0;
    }
}
void func_8007A74C_jp(u8 x, u8 y, u8 color, const u8* msg) {
    DebugPrint2Buffer* buf = &debug_print2_buffer[debug_print2_count];
    debug_print_flg |= DEBUG_MODE_PRINT2_FLAG;
    /* Preserve the native post-copy count check and trailing terminator. */
    if (debug_print2_count < DEBUG_MODE_PRINT2_BUF_COUNT) {
        u8* dest;
        s16 i;
        buf->x = x;
        buf->y = y;
        buf->color = color;
        dest = buf->msg;
        i = 0;
        while ((*dest++ = *msg++) != 0) {
            if (i++ >= 41) {
                break;
            }
        }
        *dest = 0;
        debug_print2_count++;
    }
}
void Debug_Print2_output(gfxprint* print) {
    s32 i;
    for (i = 0; i < debug_print2_count; i++) {
        gfxprint_color(print, debug_print2_colors[debug_print2_buffer[i].color].r,
                       debug_print2_colors[debug_print2_buffer[i].color].g,
                       debug_print2_colors[debug_print2_buffer[i].color].b,
                       debug_print2_colors[debug_print2_buffer[i].color].a);
        gfxprint_locate8x8(print, debug_print2_buffer[i].x, debug_print2_buffer[i].y);
        gfxprint_printf(print, RO_STR_80116834_jp, debug_print2_buffer[i].msg);
    }
}
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/69E2C0/Debug_mode_input.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/69E2C0/Debug_mode_output_sub.s")
extern const char RO_STR_80116974_jp[], RO_STR_80116994_jp[];
void Debug_mode_zelda_malloc_info_output(gfxprint* print) {
    size_t max, free, alloc;
    if (zelda_MallocIsInitalized()) {
        GraphicsContext* gfx = gamePT->gfxCtx;
        TwoHeadGfxArena* arena = &gfx->polyOpa;
        u32 graph = THA_GA_getFreeBytes(arena);
        zelda_GetFreeArena(&max, &free, &alloc);
        gfxprint_color(print, 200, 200, 250, 255);
        gfxprint_locate8x8(print, 3, 23);
        gfxprint_printf(print, RO_STR_80116974_jp, max);
        gfxprint_locate8x8(print, 3, 24);
        gfxprint_printf(print, RO_STR_80116994_jp, free);
        gfxprint_locate8x8(print, 3, 25);
        gfxprint_printf(print, "graph_alloc ﾉｺﾘ     %x", graph);
    }
}
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/69E2C0/Debug_mode_output.s")
