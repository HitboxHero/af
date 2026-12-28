#ifndef M_SUBMENU_OVL
#define M_SUBMENU_OVL

#include "ultra64.h"
#include "m_submenu.h"
#include "other_types.h"
#include "unk.h"

struct Editor;
struct BoardOverlay;
struct GraphicsContext;
struct Game_Play;
struct Submenu;
struct PreRender;
struct Mail_c;

// TODO: Consider merging this two typedefs into one
typedef void (*SubmenuProgramOverlayFunc)(struct Submenu*);

typedef void (*struct_8085E9B0_unk_10670_unk_00)(struct Submenu*);
typedef void (*struct_8085E9B0_unk_10670_unk_04)(struct Submenu*, struct Game_Play*);

typedef struct SubmenuProgramOverlay {
    /* 0x00 */ RomOffset vromStart;
    /* 0x00 */ RomOffset vromEnd;
    /* 0x08 */ void* vramStart;
    /* 0x0C */ void* vramEnd;
    /* 0x10 */ SubmenuProgramOverlayFunc construct; // name based on original function names
    /* 0x14 */ SubmenuProgramOverlayFunc destruct;  // name based on original function names
    /* 0x18 */ SubmenuProgramOverlayFunc set_proc;  // name based on original function names
    /* 0x1C */ s32 unk_1C;
} SubmenuProgramOverlay; // size = 0x20

typedef struct struct_mSM_return_func_arg1 {
    /* 0x00 */ UNK_TYPE1 unk_00[0x4];
    /* 0x04 */ UNK_TYPE unk_04;
    /* 0x08 */ UNK_TYPE unk_08;
    /* 0x0C */ struct_8085E9B0_unk_10670_unk_00 unk_0C;
    /* 0x10 */ struct_8085E9B0_unk_10670_unk_04 unk_10;
    /* 0x14 */ UNK_TYPE unk_14;
    /* 0x18 */ UNK_TYPE1 unk_18[0x14];
    /* 0x2C */ UNK_TYPE unk_2C;
    /* 0x30 */ UNK_TYPE unk_30;
} struct_mSM_return_func_arg1; // size >= 0x34

typedef struct struct_mSM_move_Move_arg1 {
    /* 0x00 */ UNK_TYPE1 unk_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ UNK_TYPE1 unk_08[0x10];
    /* 0x18 */ f32 unk_18[2];
    /* 0x20 */ f32 unk_20[2];
    /* 0x28 */ UNK_TYPE1 unk_28[0x8];
    /* 0x30 */ UNK_TYPE4 unk_30;
    /* 0x34 */ UNK_TYPE4 unk_34;
} struct_mSM_move_Move_arg1; // size >= 0x38

typedef struct struct_mSM_move_chg_base_arg0 {
    /* 0x00 */ UNK_TYPE1 unk_00[0x4];
    /* 0x04 */ UNK_TYPE4 unk_04;
    /* 0x08 */ UNK_TYPE1 unk_08[0x28];
    /* 0x04 */ UNK_TYPE4 unk_30;
    /* 0x04 */ u32 unk_34;
} struct_mSM_move_chg_base_arg0;

typedef struct struct_func_8085D43C_jp_arg2 {
    /* 0x0 */ RomOffset vromStart;
    /* 0x4 */ RomOffset vromEnd;
} struct_func_8085D43C_jp_arg2; // size = 0x8

typedef struct struct_8085E9B0_unk_10000 {
    /* 0x10000 */ void* unk_00;
    /* 0x10004 */ s32 unk_04;
    /* 0x10008 */ void* unk_08;
    /* 0x1000C */ void* tagBank;
    /* 0x10010 */ void* handBank;
    /* 0x10014 */ s16 playerMainAnimeIdx;
    /* 0x10016 */ s16 playerItemAnimeIdx;
    /* 0x10018 */ s16 changePlayerMainAnimeIdx;
    /* 0x1001A */ s16 playerAnimeTimer;
    /* 0x1001C */ s16 unk_1C;
    /* 0x1001E */ u8 unk_1E[2];
    /* 0x10020 */ u8 unk_20[0x40];
    /* 0x10060 */ void* haniwaPortraitBank;
    /* 0x10064 */ UNK_TYPE4 unk_64;
    /* 0x10068 */ SubmenuProgramOverlay* unk_68[UNK_SIZE];
} struct_8085E9B0_unk_10000; // size >= 0x6C

typedef struct struct_8085E9B0_unk_10088 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 procStatus;
    /* 0x08 */ UNK_TYPE4 unk_08;
    /* 0x0C */ struct_8085E9B0_unk_10670_unk_00 unk_0C;
    /* 0x10 */ struct_8085E9B0_unk_10670_unk_04 unk_10;
    /* 0x14 */ UNK_TYPE4 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ void* resources;
    /* 0x2C */ UNK_TYPE1 unk_2C[4];
    /* 0x30 */ s32 nextProc;
    /* 0x34 */ u32 transition;
    /* 0x38 */ UNK_TYPE4 unk_38;
    /* 0x3C */ UNK_TYPE4 unk_3C;
    /* 0x40 */ UNK_TYPE4 unk_40;
    /* 0x44 */ UNK_TYPE4 unk_44;
} struct_8085E9B0_unk_10088; // size = 0x48

typedef struct struct_8085E9B0_unk_10670 {
    /* 0x00 */ struct_8085E9B0_unk_10670_unk_00 unk_00;
    /* 0x04 */ struct_8085E9B0_unk_10670_unk_04 unk_04;
    /* 0x08 */ UNK_FUN_PTR unk_08;
    /* 0x0C */ UNK_FUN_PTR unk_0C;
    /* 0x10 */ void (*tagMove)(struct Submenu*, struct struct_8085E9B0_unk_10088*);
    /* 0x14 */ void (*unk_14)(struct Submenu*, struct Game_Play*, s32);
    /* 0x18 */ UNK_TYPE1 unk_18[0x4];
    /* 0x1C */ UNK_TYPE4 unk_1C;
    /* 0x20 */ UNK_TYPE4 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u16 unk_26;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
} struct_8085E9B0_unk_10670; // size >= 0x30

typedef void (*struct_8085E9B0_unk_106A4)(struct Submenu*, struct_mSM_return_func_arg1*);
typedef void (*struct_8085E9B0_unk_106A8)(struct Submenu*, struct_mSM_move_Move_arg1*);
typedef void (*struct_8085E9B0_unk_106AC)(struct Submenu*, struct_mSM_return_func_arg1*);
typedef void (*struct_8085E9B0_unk_106B0)(struct_mSM_move_chg_base_arg0*, u32);
typedef void (*struct_8085E9B0_unk_106B4)(struct GraphicsContext*);
typedef void (*struct_8085E9B0_unk_106B8)(struct GraphicsContext*, struct PreRender*, s32, s32, s32);
typedef void (*struct_8085E9B0_unk_106BC)(struct GraphicsContext*, struct PreRender*, f32, f32, s16);
typedef void (*struct_8085E9B0_unk_106C0)(struct GraphicsContext*, f32, f32, f32, u16, s32, s32, s32, s32);
typedef void (*struct_8085E9B0_unk_106C4)(struct GraphicsContext*, f32, f32, f32, struct Mail_c*, s32, s32);
typedef void (*struct_8085E9B0_unk_106C8)(struct Submenu*, struct GraphicsContext*, s32);
typedef void (*struct_8085E9B0_unk_106CC)(struct Submenu*, void**, struct_func_8085D43C_jp_arg2*);

typedef struct struct_8085E9B0 {
    /* 0x00000 */ UNK_TYPE1 unk_00000[0x10000];
    /* 0x10000 */ struct_8085E9B0_unk_10000 unk_10000;
    /* 0x1006C */ UNK_TYPE1 unk_1006C[0x1C];
    /* 0x10088 */ struct_8085E9B0_unk_10088 unk_10088[SUBMENU_PROGRAM_MAX];
    /* 0x10670 */ struct_8085E9B0_unk_10670 unk_10670;
    /* 0x106A0 */ s32 animationFlag;
    /* 0x106A4 */ struct_8085E9B0_unk_106A4 returnFunc;
    /* 0x106A8 */ struct_8085E9B0_unk_106A8 moveMove;
    /* 0x106AC */ struct_8085E9B0_unk_106AC moveEnd;
    /* 0x106B0 */ struct_8085E9B0_unk_106B0 moveChgBase;
    /* 0x106B4 */ struct_8085E9B0_unk_106B4 setCharMatrix;
    /* 0x106B8 */ struct_8085E9B0_unk_106B8 cbufCopy;
    /* 0x106BC */ struct_8085E9B0_unk_106BC setDrawMode;
    /* 0x106C0 */ struct_8085E9B0_unk_106C0 drawItem;
    /* 0x106C4 */ struct_8085E9B0_unk_106C4 drawMail;
    /* 0x106C8 */ struct_8085E9B0_unk_106C8 setupView;
    /* 0x106CC */ struct_8085E9B0_unk_106CC unk_106CC;
    /* 0x106D0 */ struct TagOverlay* tag;
    /* 0x106D4 */ struct HandOverlay* hand;
    /* 0x106D8 */ struct HaniwaPortraitOverlay* haniwaPortrait;
    /* 0x106DC */ struct InventoryOverlay* inventory;
    /* 0x106E0 */ struct Editor* editor;
    /* 0x106E4 */ struct BoardOverlay* board;
    /* 0x106E8 */ void* addressOverlay;
    /* 0x106EC */ struct NativeMailboxTagState* mailbox;
    /* 0x106F0 */ struct NativeHaniwaTagState* unk_106F0;
    /* 0x106F4 */ void* unk_106F4;
    /* 0x106F8 */ void* unk_106F8;
    /* 0x106FC */ void* unk_106FC;
    /* 0x10700 */ void* unk_10700;
    /* 0x10704 */ void* unk_10704;
    /* 0x10708 */ struct MapOverlay* map;
    /* 0x1070C */ struct NativeNoticeOverlay* noticeOverlay;
    /* 0x10710 */ void* unk_10710;
    /* 0x10714 */ struct TagCPMailView* cpMail;
    /* 0x10718 */ void* unk_10718;
    /* 0x1071C */ struct TagListView* tagList;
    /* 0x10720 */ struct CatalogOverlay* catalog;
    /* 0x10724 */ u8 unk_10724;
    /* 0x10725 */ u8 leditExists;
    /* 0x10726 */ UNK_TYPE1 unk_10726[6];
    /* 0x1072C */ Mtx* unk_1072C;
} struct_8085E9B0; // size = 0x10730

void mSM_menu_ovl_init(struct Submenu* submenu);

#endif
