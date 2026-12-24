#include "global.h"
#include "speed_meter.h"

typedef struct MeterBar {
    s32 total;
    s32 used;
    u16 background;
    u16 fill_color;
    s32 left;
    s32 right;
    s32 top;
    s32 bottom;
} MeterBar;


void func_800D88A0_jp(struct_80145020_jp* meter, s32 x, s32 y) {
    meter->x = x;
    meter->y = y;
}
void func_800D88B0_jp(struct_80145020_jp* meter) {
    func_800D88A0_jp(meter, 32, 22);
}
void func_800D88D4_jp(struct_80145020_jp* meter) {
}
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/speed_meter/func_800D88E0_jp.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/speed_meter/func_800D8A54_jp.s")
void func_800D8DD4_jp(MeterBar* bar, s32 total, s32 used, u16 background, u16 fill_color, s32 left, s32 right, s32 top, s32 bottom) {
    bar->total = total;
    bar->used = used;
    bar->background = background;
    bar->fill_color = fill_color;
    bar->left = left;
    bar->right = right;
    bar->top = top;
    bar->bottom = bottom;
}
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/speed_meter/func_800D8E18_jp.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/speed_meter/func_800D9018_jp.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/speed_meter/func_800D93F4_jp.s")
