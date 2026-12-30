#ifndef BG_ITEM_COMMON_H
#define BG_ITEM_COMMON_H

#include "m_actor.h"
#include "libc/stddef.h"
#include "m_field_item_table.h"

typedef struct BgItemTimedEffect {
    /* 0x00 */ xyz_t position;
    /* 0x0C */ u16 item;
    /* 0x0E */ u8 ticks;
    /* 0x0F */ u8 active;
    /* 0x10 */ u8 frames;
    /* 0x11 */ u8 unk_11[3];
} BgItemTimedEffect; // size = 0x14

typedef struct BgItemRestoreEntry {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ xyz_t position;
    /* 0x3C */ u8 unk_3C[6];
    /* 0x42 */ u16 item;
    /* 0x44 */ u8 unk_44[2];
    /* 0x46 */ s16 swingAngle;
    /* 0x48 */ s16 swingStep;
    /* 0x4A */ u8 unk_4A[2];
    /* 0x4C */ s16 active;
    /* 0x4E */ s16 swingTimer;
    /* 0x50 */ u8 unk_50[2];
    /* 0x52 */ s16 leftFrames;
    /* 0x54 */ u8 unk_54[4];
} BgItemRestoreEntry; // size = 0x58

typedef struct BgItemActionEntry BgItemActionEntry;
typedef void (*BgItemEntryProc)(BgItemActionEntry* entry);
struct Game_Play;
typedef void (*BgItemDrawProc)(struct Game_Play*, void*, BgItemActionEntry*);

struct BgItemActionEntry {
    /* 0x00 */ BgItemEntryProc update;
    /* 0x04 */ BgItemDrawProc draw;
    /* 0x08 */ BgItemEntryProc action;
    /* 0x0C */ s16 mode;
    /* 0x0E */ u16 item;
    /* 0x10 */ u16 displayItem;
    /* 0x12 */ u8 unk_12[2];
    /* 0x14 */ xyz_t position;
    /* 0x20 */ xyz_t groundPosition;
    /* 0x2C */ xyz_t scale;
    /* 0x38 */ xyz_t displacement;
    /* 0x44 */ s_xyz angle;
    /* 0x4A */ u16 unk_4A;
    /* 0x4C */ s16 dropTime;
    /* 0x4E */ u8 unk_4E[2];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ s16 unk_54;
    /* 0x56 */ s16 unk_56;
    /* 0x58 */ s16 yaw;
    /* 0x5A */ u8 unk_5A[2];
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 accelerationY;
    /* 0x68 */ u16 flags;
    /* 0x6A */ s16 unk_6A;
    /* 0x6C */ s16 fadeStep;
    /* 0x6E */ u8 opacity;
    /* 0x6F */ u8 unk_6F;
    /* 0x70 */ u16 targetItem;
    /* 0x72 */ u16 fadeProgress;
    /* 0x74 */ u16 unk_74;
    /* 0x76 */ u8 unk_76[2];
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ s16 startDelay;
    /* 0x7E */ u8 unk_7E[2];
    /* 0x80 */ f32 totalDistanceY;
    /* 0x84 */ u16 fadeDelay;
    /* 0x86 */ u8 unk_86[2];
    /* 0x88 */ Actor* linkedActor;
    /* 0x8C */ s16 transitionDelay;
    /* 0x8E */ u8 unk_8E[2];
}; // size = 0x90

typedef char BgItemActionEntrySizeCheck[(sizeof(BgItemActionEntry) == 0x90) ? 1 : -1];
typedef char BgItemActionEntryVelocityOffsetCheck[(offsetof(BgItemActionEntry, accelerationY) == 0x64) ? 1 : -1];

/* Native background-item clip allocation extends beyond the common header view. */
typedef struct BgItemClipDropView {
    u8 clipPrefix[0x48];
    BgItemActionEntry* dropTable;
} BgItemClipDropView;
typedef char BgItemClipDropOffsetCheck[(offsetof(BgItemClipDropView, dropTable) == 0x48) ? 1 : -1];

typedef struct BgItemSetEntry {
    /* 0x00 */ s32 active;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[2];
    /* 0x0E */ u16 item;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ xyz_t position;
} BgItemSetEntry;

typedef struct BgItemGroundEffect {
    /* 0x00 */ xyz_t position;
    /* 0x0C */ f32 scale;
    /* 0x10 */ s16 type;
    /* 0x12 */ u16 item;
    /* 0x14 */ s16 phase;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ u8 unk_18[2];
    /* 0x1A */ u16 key;
} BgItemGroundEffect; // size = 0x1C

typedef struct BgItemShineEffect {
    xyz_t position;
    u16 item;
    u16 mode;
} BgItemShineEffect; // 0x10

typedef struct BgItemHoleEffect {
    xyz_t position;
    f32 scale;
    s_xyz angle;
    s16 mode;
    u16 holeItem;
    u16 item;
    u16 counter;
    u16 maxCounter;
    u16 waitCounter;
    u16 unk_22;
} BgItemHoleEffect; // 0x24

typedef struct BgItemDrawPosition {
    MtxF matrix;
    void* unk_40;
    s16 nextAddCount;
    u8 cullFlag;
    s8 subIndex;
} BgItemDrawPosition; // 0x48

typedef struct BgItemDrawTableView {
    BgItemDrawPosition position[257];
    u16* startIndex;
    u16 drawTypeCount;
    u16 unk_484E;
    s16 drawFlag;
    s8 blockX;
    s8 blockZ;
} BgItemDrawTableView;
typedef char BgItemDrawTableSizeCheck[(sizeof(BgItemDrawTableView) == 0x4854) ? 1 : -1];

typedef struct BgItemTypeData {
    s8 unk_00;
    s16 type;
    f32* posXTable;
    f32* posZTable;
} BgItemTypeData;
typedef char BgItemTypeDataSizeCheck[(sizeof(BgItemTypeData) == 0xC) ? 1 : -1];

/* Original N64 common-info prefix. Table roles are corroborated by the
 * seasonal actor initializers and the corresponding GameCube source. */
typedef struct BgItemCommonInfo {
    /* 0x00 */ void* drawPartTable;
    /* 0x04 */ void* typeDataTable;
    /* 0x08 */ f32* posTable;
    /* 0x0C */ u16* palettes[7];
    /* 0x28 */ u8 unk_28[4];
} BgItemCommonInfo;
typedef char BgItemCommonInfoSizeCheck[(sizeof(BgItemCommonInfo) == 0x2C) ? 1 : -1];

typedef struct BgItemCommonData {
    BgItemDrawTableView drawTable[4];
    /* 0x12150 */ u8 blockInfo[0x404];
    /* 0x12554 */ mFIItemTable itemTable;
    BgItemCommonInfo commonInfo;
    BgItemGroundEffect pit[13];
    BgItemActionEntry drop[3];
    BgItemHoleEffect hole[1];
    BgItemShineEffect shine[1];
    BgItemRestoreEntry tenCoin[5];
    BgItemTimedEffect fade[3];
    s32 (*talkDisplayLimitCheck)(s32);
    Actor* actor;
    u16 flags;
    u8 unk_12B12[0x12];
    s32 drawOrder[4];
} BgItemCommonData; // native prefix through draw-table order
typedef char BgItemCommonOrderOffsetCheck[(offsetof(BgItemCommonData, drawOrder) == 0x12B24) ? 1 : -1];

typedef char BgItemCommonInfoOffsetCheck[(offsetof(BgItemCommonData, commonInfo) == 0x12598) ? 1 : -1];
typedef char BgItemCommonTalkOffsetCheck[(offsetof(BgItemCommonData, talkDisplayLimitCheck) == 0x12B08) ? 1 : -1];
typedef char BgItemCommonFlagsOffsetCheck[(offsetof(BgItemCommonData, flags) == 0x12B10) ? 1 : -1];

typedef struct BgItemTreeCutInfo {
    u16 tree;
    s16 cutCount;
} BgItemTreeCutInfo;

struct GraphicsContext;
typedef struct BgItemDrawListView BgItemDrawListView;
typedef void (*BgItemNativeDrawProc)(struct GraphicsContext*, Gfx**, BgItemDrawListView*, BgItemDrawPosition*, Gfx**);
/* The native dispatch uses only the first field of this descriptor. */
struct BgItemDrawListView {
    BgItemNativeDrawProc draw;
    u8 gfxIndex;
    u8 matrixIndex;
};

typedef struct BgItemSingleDrawView {
    MtxF matrix;
    u8 unk_40[2];
    u8 alpha;
    u8 unk_43;
    s8 gfxIndex;
} BgItemSingleDrawView;

typedef struct BgItemDrawPartView {
    Gfx** displayListTable;
    s32 drawListCount;
    BgItemDrawListView** drawListTable;
} BgItemDrawPartView;

/* Native multi-item shadow descriptor, shared by all four seasonal overlays. */
typedef struct BgItemShadowListNative BgItemShadowListNative;

typedef void (*BgItemShadowProcNative)(
    struct GraphicsContext*,
    Gfx**,
    BgItemDrawListView*,
    s32,
    Vtx*,
    BgItemDrawPosition*,
    Gfx**
);

struct BgItemShadowListNative {
    BgItemShadowProcNative draw;
    u8 gfxIndex;
    u8 matrixIndex;
};

typedef struct BgItemShadowPartNative {
    BgItemDrawPartView body;
    u32 vertexCount;
    Vtx* vertices;
    f32 shadowLength;
    u8* fixTable;
    BgItemShadowListNative* shadow;
} BgItemShadowPartNative;

typedef char BgItemShadowCountCheck[
    (offsetof(BgItemShadowPartNative, vertexCount) == 0xC) ? 1 : -1];

typedef char BgItemShadowDescriptorCheck[
    (offsetof(BgItemShadowPartNative, shadow) == 0x1C) ? 1 : -1];

typedef char BgItemShadowPartSizeCheck[
    (sizeof(BgItemShadowPartNative) == 0x20) ? 1 : -1];

/* Native eight-byte drawing-table entry, confirmed against all seasons. */
typedef struct BgItemDrawPartTable {
    BgItemShadowPartNative* part;
    u16 flags;
} BgItemDrawPartTable;
typedef char BgItemDrawPartTableSizeCheck[(sizeof(BgItemDrawPartTable) == 8) ? 1 : -1];

#endif
