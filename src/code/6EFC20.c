#include "global.h"
#include "m_common_data.h"
#include "6EFC20.h"

/* Native 0x28-byte item-label state; unlike GC, item names occupy 10 bytes. */
typedef struct {
    f32 pos_x, pos_y, opacity, trans_x, trans_y, scale;
    s16 timer;
    u16 item_no;
    u8 mode;
    u8 item_name[10];
    u8 draw_type;
} WatchStepState;

typedef struct {
    f32 opacity;
    s16 timer;
    u8 mode;
    u8 draw_type;
} NavigateState;

typedef struct {
    f32 opacity;
    u32 all_money;
    u8 unk_08[4];
} MoneyConfirmationState;

extern WatchStepState B_801446A0_jp;
extern NavigateState B_801446C8_jp;
extern MoneyConfirmationState B_FLT_801446D0_jp;
void func_800CC9C4_jp(void);
#define navigate_camera_ct func_800CC9C4_jp
void func_800CCE08_jp(void);
#define mWt_mybell_confirmation_ct func_800CCE08_jp
u32 func_800CD59C_jp(void);
#define get_all_money func_800CD59C_jp

void watch_my_step_ct(void) {
    bzero(&B_801446A0_jp, sizeof(WatchStepState));
    B_801446A0_jp.item_no = 0;
    navigate_camera_ct();
    mWt_mybell_confirmation_ct();
}
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6EFC20/watch_my_step_move.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6EFC20/watch_my_step_draw.s")
void navigate_camera_ct(void) {
    bzero(&B_801446C8_jp, sizeof(NavigateState));
}
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6EFC20/func_800CC9EC_jp.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6EFC20/func_800CCB44_jp.s")
void mWt_mybell_confirmation_ct(void) {
    bzero(&B_FLT_801446D0_jp, sizeof(MoneyConfirmationState));
    B_FLT_801446D0_jp.all_money = get_all_money();
}
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6EFC20/func_800CCE40_jp.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6EFC20/func_800CD194_jp.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6EFC20/func_800CD59C_jp.s")
