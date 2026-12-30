#ifndef M_CLIP_H
#define M_CLIP_H

#include "ultra64.h"
#include "unk.h"
#include "color.h"
#include "z64math.h"

struct Actor;
struct ActorOverlay;
struct Clip_unk_040_unk_14_arg0;
struct Clip_unk_07C_unk_0_arg0;
struct FurnitureActor;
struct Game_Play;
struct DemoClip;
struct Game;
struct ObjectExchangeBank;
struct ObjectStatus;
struct ShadowData;
struct struct_801161E8_jp;
struct struct_809AEFA4;
struct StructureActor;
struct StructureClip;
struct ToolClip;
struct WeatherClip;
struct xyz_t;
struct Arrange_Room;

typedef s32 (*NpcSetupActorProc)(struct Game_Play*, u16, s8, s32, s16, s32, s32, s32, s32);

typedef UNK_RET (*Clip_unk_040_unk_04)(struct ActorOverlay*, const u8*, size_t, s32);
typedef UNK_RET (*Clip_unk_040_unk_08)(void);
typedef UNK_PTR (*Clip_unk_040_unk_0C)(size_t, const u8*, s32);
typedef UNK_RET (*Clip_unk_040_unk_10)(struct Actor*);
typedef UNK_RET (*Clip_unk_040_unk_14)(struct Clip_unk_040_unk_14_arg0*, u16);
typedef UNK_RET (*Clip_unk_040_unk_BC)(struct Actor*, struct Game_Play*);
typedef void (*Clip_unk_040_unk_C0)(struct Actor*, struct Game_Play*, struct struct_809AEFA4*);
typedef UNK_RET (*Clip_unk_040_unk_C4)(struct Actor*, struct Game_Play*);
typedef UNK_RET (*Clip_unk_040_unk_C8)(struct Actor*, struct Game_Play*);
typedef UNK_RET (*Clip_unk_040_unk_CC)(struct Actor*, struct Game_Play*);
typedef UNK_RET (*Clip_unk_040_unk_D0)(struct Actor*, struct Game_Play*);
typedef UNK_RET (*Clip_unk_040_unk_E4)(struct Actor*, struct Game_Play*);
typedef UNK_RET (*Clip_unk_040_unk_E8)(void);
typedef UNK_RET (*Clip_unk_040_unk_EC)(struct ObjectStatus*, s16, s16);
typedef UNK_RET (*Clip_unk_040_unk_F0)(struct ObjectStatus*, struct Actor*);
typedef s32 (*Clip_unk_040_unk_F4)(struct ObjectStatus*, struct Actor*);
typedef void (*NpcAnimationInitProc)(struct Actor*, s32, s32);
typedef void (*Clip_unk_040_unk_10C)(struct Actor*, f32, f32);
typedef UNK_RET (*Clip_unk_040_unk_110)(struct Actor*, struct Game_Play*, UNK_TYPE, UNK_TYPE);
typedef UNK_RET (*Clip_unk_040_unk_118)(struct Actor*);

typedef struct NpcOverlaySlot {
    /* 0x0 */ u8* buffer;
    /* 0x4 */ s32 used;
} NpcOverlaySlot; // size = 0x8

typedef struct NpcAttention {
    /* 0x0 */ u8 type;
    /* 0x4 */ struct Actor* actor;
    /* 0x8 */ xyz_t pos;
} NpcAttention; // size = 0x14

typedef struct Clip_unk_040 {
    /* 0x000 */ NpcSetupActorProc setupActor_proc;
    /* 0x004 */ Clip_unk_040_unk_04 unk_04;
    /* 0x008 */ Clip_unk_040_unk_08 unk_08;
    /* 0x00C */ Clip_unk_040_unk_0C unk_0C;
    /* 0x010 */ Clip_unk_040_unk_10 unk_10;
    /* 0x014 */ Clip_unk_040_unk_14 unk_14;
    /* 0x018 */ UNK_TYPE1 unk_18[4];
    /* 0x01C */ struct Npc* keepActors[9];
    /* 0x040 */ int keepActorUsed[9];
    /* 0x064 */ NpcOverlaySlot keepNOverlay[1];
    /* 0x06C */ NpcOverlaySlot keepSOverlay[1];
    /* 0x074 */ NpcOverlaySlot keepKOverlay[2];
    /* 0x084 */ NpcOverlaySlot keepEOverlay[2];
    /* 0x094 */ NpcAttention attentionRequest;
    /* 0x0A8 */ NpcAttention attention;
    /* 0x0BC */ Clip_unk_040_unk_BC unk_BC;
    /* 0x0C0 */ Clip_unk_040_unk_C0 unk_C0;
    /* 0x0C4 */ Clip_unk_040_unk_C4 unk_C4;
    /* 0x0C8 */ Clip_unk_040_unk_C8 unk_C8;
    /* 0x0CC */ Clip_unk_040_unk_CC unk_CC;
    /* 0x0D0 */ Clip_unk_040_unk_D0 unk_D0;
    /* 0x0D4 */ Clip_unk_040_unk_D0 unk_D4;
    /* 0x0D8 */ Clip_unk_040_unk_D0 unk_D8;
    /* 0x0DC */ UNK_TYPE1 unk_DC[8];
    /* 0x0E4 */ Clip_unk_040_unk_E4 unk_E4;
    /* 0x0E8 */ Clip_unk_040_unk_E8 unk_E8;
    /* 0x0EC */ Clip_unk_040_unk_EC unk_EC;
    /* 0x0F0 */ Clip_unk_040_unk_F0 unk_F0;
    /* 0x0F4 */ Clip_unk_040_unk_F4 unk_F4;
    /* 0x0F8 */ UNK_TYPE1 unk_F8[4];
    /* 0x0FC */ s32 (*set_head_request_act_proc)(struct Actor*, u8, u8, struct Actor*, xyz_t*);
    /* 0x100 */ void (*unk_100)(struct Actor*);
    /* 0x104 */ NpcAnimationInitProc animation_init_proc;
    /* 0x108 */ UNK_TYPE1 unk_108[0x4];
    /* 0x10C */ Clip_unk_040_unk_10C unk_10C;
    /* 0x110 */ Clip_unk_040_unk_110 unk_110;
    /* 0x114 */ UNK_TYPE1 unk_114[0x4];
    /* 0x118 */ Clip_unk_040_unk_118 unk_118;
} Clip_unk_040; // size >= 0x11C

typedef void (*Clip_unk_060_unk_04)(void);
typedef struct Clip_unk_060 {
  /* 0x0 */ struct Actor* actor;
  /* 0x4 */ Clip_unk_060_unk_04 unk_4;
  /* 0x8 */ void (*changeToNaked)(s32, s32);
  /* 0xC */ void (*changeToCloth)(s32, s32);
} Clip_unk_060; // size = 0x10

typedef UNK_RET (*Clip_unk_068)(void);

typedef UNK_RET (*Clip_unk_06C_unk_00)(UNK_TYPE);
typedef UNK_RET (*Clip_unk_06C_unk_04)(UNK_TYPE);
typedef UNK_RET (*Clip_unk_06C_unk_08)(UNK_TYPE);

typedef struct Clip_unk_078 {
    /* 0x00 */ Clip_unk_06C_unk_00 unk_00;
    /* 0x04 */ Clip_unk_06C_unk_04 unk_04;
    /* 0x08 */ Clip_unk_06C_unk_08 unk_08;
} Clip_unk_06C; // size >= 0xC

typedef void (*Clip_unk_070_unk_0C)(void);
typedef struct Clip_unk_070 {
    /* 0x00 */ struct Actor* actor;
    /* 0x04 */ s32 (*changeWall)(u16);
    /* 0x08 */ s32 (*changeCarpet)(u16);
    /* 0x0C */ Clip_unk_070_unk_0C unk_C;
    /* 0x10 */ void (*restoreDefaults)(void);
} Clip_unk_070; // size = 0x14

typedef void (*Clip_unk_074_unk_04)(struct Game_Play* game_play, struct ShadowData* shadowData, s32 unk2);
typedef void (*Clip_unk_074_unk_30)(UNK_TYPE, UNK_TYPE, UNK_TYPE, UNK_TYPE);

typedef struct Clip_unk_074 {
    /* 0x00 */ u8* itemData;
    /* 0x04 */ Clip_unk_074_unk_04 unk_04;
    /* 0x08 */ UNK_TYPE1 unk_08[0x18];
    /* 0x20 */ s32 (*pitExitProc)(u16, s32, s32, u16);
    /* 0x24 */ UNK_TYPE1 unk_24[0xC];
    /* 0x30 */ Clip_unk_074_unk_30 unk_30;
    /* 0x34 */ UNK_TYPE1 unk_34[0x4];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 (*playerDropEntry)(struct Game_Play*, u16, s32, s32, s32);
    /* 0x40 */ u8 unk_40[4];
    /* 0x44 */ void* effectTable;
} Clip_unk_074; // size >= 0x48

typedef UNK_RET (*Clip_unk_07C_unk_0)(struct Clip_unk_07C_unk_0_arg0*, UNK_TYPE);
typedef void (*Clip_unk_07C_unk_4)(struct ObjectExchangeBank*);
typedef struct Clip_unk_07C {
    /* 0x00 */ Clip_unk_07C_unk_0 unk_0;
    /* 0x04 */ Clip_unk_07C_unk_4 unk_4;
} Clip_unk_07C; // size >= 0x8
typedef s32 (*Clip_unk_080_unk_04)(struct Game* game, u16 ftr, s32* utX, s32* utZ, u16* rotation,
                                            s32* squareOffs, s32* layer);
typedef void (*Clip_unk_080_unk_24)(void);
typedef s32 (*Clip_unk_080_unk_28)(struct Game* game, u16 ftr, s32 res,s32 utX, s32 utZ, u16 rotation,
                                            s32 squareOffs, s32 layer);
typedef UNK_RET (*Clip_unk_080_unk_34)(struct FurnitureActor* furnitureActor, struct Actor* myHouseActor, struct Game_Play* game_play, f32 arg0, f32 arg1);
typedef s32 (*Clip_unk_080_unk_5C)(struct xyz_t* pos);
typedef s32 (*Clip_unk_080_unk_68)(struct xyz_t* pos);
typedef s32 (*MyRoomGetFurnitureProc)(u16* item, s32* furnitureId, s32 unitX, s32 unitZ, s16 layer);
typedef void (*MyRoomRemoveFurnitureProc)(s32 furnitureId);
struct My_Room;

typedef struct MyRoomClip {
    /* 0x00 */ struct My_Room* room;
    /* 0x04 */ Clip_unk_080_unk_04 unk_04;
    /* 0x08 */ UNK_TYPE1 unk_08[4];
    /* 0x0C */ void (*furnitureToItemBag)(struct Game*);
    /* 0x10 */ UNK_TYPE1 unk_10[0xC];
    /* 0x1C */ MyRoomGetFurnitureProc getFurniture;
    /* 0x20 */ MyRoomRemoveFurnitureProc removeFurniture;
    /* 0x24 */ Clip_unk_080_unk_24 unk_24;
    /* 0x28 */ Clip_unk_080_unk_28 unk_28;
    /* 0x2C */ UNK_TYPE1 unk_2C[0x34 - 0x2C];
    /* 0x34 */ Clip_unk_080_unk_34 unk_34; // open close proc
    /* 0x38 */ s8 unk_38[0x54 - 0x38];
    /* 0x54 */ void (*emuInteraction)(struct FurnitureActor*, struct My_Room*, struct Game_Play*, s32);
    /* 0x58 */ s8 unk_58[4];
    /* 0x5C */ Clip_unk_080_unk_5C unk_5C;
    /* 0x60 */ UNK_TYPE1 unk_60[0x68 - 0x60];
    /* 0x68 */ Clip_unk_080_unk_68 unk_68;
} MyRoomClip; // size >= 0x6C

typedef struct StructureClipOverlayInfo {
    /* 0x00 */ s8* overlayPointer;
    /* 0x04 */ s32 used;
} StructureClipOverlayInfo; // size = 0x8

// Multiple instances of the same actor (or instances of different actors that share the same object/palette) can use the
// same `StructureClipSegmentInfo` to retrieve that object and palette. This struct represents a single instance of one
// such actor; the `StructureClipSegmentInfo` has a list of all instances that share the same object and palette.
typedef struct StructureClipInstanceInfo {
    /* 0x0 */ f32 posX;
    /* 0x4 */ f32 posZ;
    /* 0x8 */ s16 unk_08;
    /* 0xA */ u16 fgName;
} StructureClipInstanceInfo; // size = 0xC

typedef struct StructureClipSegmentInfo {
    /* 0x00 */ s16 type; // see `StructureType` and `StructurePalette`
    /* 0x02 */ u8 instanceCount;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ StructureClipInstanceInfo instances[9];
    /* 0x70 */ s32 segment;
} StructureClipSegmentInfo; // size = 0x74

typedef struct Actor* (*StructureClipSetupActorProc)(struct Game_Play*, u16, f32, f32, s16);
typedef void (*StructureClipGetOverlayAreaProc)(struct ActorOverlay*, size_t);
typedef void (*StructureClipFreeOverlayAreaProc)(struct ActorOverlay*);
typedef struct Actor* (*StructureClipGetActorAreaProc)(void);
typedef void (*StructureClipFreeActorAreaProc)(struct Actor*);
typedef void (*StructureClip_unk_A4)(struct ObjectExchangeBank*);
typedef void (*StructureClipRemoveInstanceProc)(StructureClipSegmentInfo*, s32, s16, struct Actor*);
// TODO: What should these *really* return?
typedef s32 (*StructureClipGetObjectSegment)(s16);
typedef u16* (*StructureClipGetPalSegment)(s16);
typedef s32 (*StructureClipGetShadowSegment)(s16);

#define STRUCTURE_CLIP_STRUCTURE_ACTOR_COUNT 9

typedef struct StructureClip {
    /* 0x000 */ StructureClipSetupActorProc setupActorProc;
    /* 0x004 */ StructureClipGetOverlayAreaProc getOverlayAreaProc;
    /* 0x008 */ StructureClipFreeOverlayAreaProc freeOverlayAreaProc;
    /* 0x00C */ StructureClipGetActorAreaProc getActorAreaProc;
    /* 0x010 */ StructureClipFreeActorAreaProc freeActorAreaProc;
    /* 0x014 */ struct StructureActor* structureActorTable[STRUCTURE_CLIP_STRUCTURE_ACTOR_COUNT];
    /* 0x038 */ s32 structureActorUsedTable[STRUCTURE_CLIP_STRUCTURE_ACTOR_COUNT];
    /* 0x05C */ StructureClipOverlayInfo overlayArea[STRUCTURE_CLIP_STRUCTURE_ACTOR_COUNT];
    /* 0x0A4 */ StructureClip_unk_A4 unk_A4;
    /* 0x0A8 */ StructureClipRemoveInstanceProc removeInstanceProc;
    /* 0x0AC */ StructureClipGetObjectSegment getObjectSegment;
    /* 0x0B0 */ StructureClipSegmentInfo objectSegmentTable[8];
    /* 0x450 */ StructureClipGetPalSegment getPalSegment;
    /* 0x454 */ StructureClipSegmentInfo paletteSegmentTable[9];
    /* 0x868 */ StructureClipGetShadowSegment getShadowSegment;
    /* 0x86C */ StructureClipSegmentInfo shadowSegmentTable[8];
    /* 0xC0C */ s32 objectExchangeBankNum;
    /* 0xC10 */ s32 unk_C10;
} StructureClip; // size = 0xC14

typedef void (*Clip_unk_090_unk_00)(s32, struct xyz_t, s32, s16, struct Game*, u16, s16, s16);
typedef void (*Clip_unk_090_unk_30)(Color_RGBA8, s16,s16,s32);
typedef s32 (*Clip_unk_090_unk_3C)(Color_RGBA8*, s32*);
typedef void (*ClipEffectKillProc)(s32 effect_id, u16 item_name);
typedef struct Clip_unk_090 {
    /* 0x00 */ Clip_unk_090_unk_00 unk_00;
    /* 0x04 */ ClipEffectKillProc effect_kill_proc;
    /* 0x08 */ UNK_TYPE1 unk_08[0x28];
    /* 0x30 */ Clip_unk_090_unk_30 unk_30;
    /* 0x34 */ s8 unk_34[0x8];
    /* 0x3C */ Clip_unk_090_unk_3C unk_3C;
    /* 0x40 */ u8 unk_40[4];
    /* 0x44 */ void (*effect_kill_all_proc)(u16 item_name);
} Clip_unk_090; // size >= 0x48

typedef void (*Clip_unk_09C_unk_C)(void);
typedef struct Clip_unk_09C {
    /* 0x00 */ struct Actor* actor;
    /* 0x04 */ u16 (*changeWall)(u16);
    /* 0x08 */ u16 (*changeFloor)(u16);
    /* 0x0C */ Clip_unk_09C_unk_C unk_C;
    /* 0x10 */ void (*restoreDefaults)(void);
} Clip_unk_09C; // size = 0x14

typedef void (*Clip_unk_0A4_unk_4)(void);

typedef struct Clip_unk_0A4 {
    /* 0x00 */ UNK_TYPE1 unk_00[0x04];
    /* 0x04 */ Clip_unk_0A4_unk_4 unk_4;
} Clip_unk_0A4;

typedef UNK_RET (*Clip_unk_0A8_unk_4)(void*);
typedef void (*Clip_unk_0A8_unk_C)(struct xyz_t*, f32, UNK_TYPE);
typedef struct Clip_unk_0A8 {
    /* 0x00 */ UNK_TYPE1 unk_00[0x04];
    /* 0x04 */ Clip_unk_0A8_unk_4 unk_04;
    /* 0x08 */ UNK_TYPE1 unk_08[0x04];
    /* 0x0C */ Clip_unk_0A8_unk_C unk_0C;
} Clip_unk_0A8; // size >= 0x8

typedef void (*Clip_unk_0B4_unk_4)(void);
typedef struct Clip_unk_0B4 {
    /* 0x00 */ struct Actor* actor;
    /* 0x04 */ Clip_unk_0B4_unk_4 unk_4;
    /* 0x08 */ void (*deleteUmbrella)(s32, s32);
} Clip_unk_0B4; // size = 0xC

typedef void (*RedmaProc)(void);

typedef struct Arrange_RoomClip{
    /* 0x0 */ struct Arrange_Room* arrangeRoomActor;
    /* 0x4 */ RedmaProc proc;
} Arrange_RoomClip; // size = 0x8

typedef void (*Clip_unk_0D0)(void);

typedef void (*Clip_unk_0D8_unk_00)(struct Game_Play* game_play);
typedef struct Clip_unk_0D8 {
    /* 0x00 */ Clip_unk_0D8_unk_00 unk_00;
} Clip_unk_0D8; // size >= 0x4

typedef struct Clip_BoxTrickData {
    /* 0x000 */ u8 blockX;
    /* 0x001 */ u8 blockZ;
    /* 0x004 */ void* data;
} Clip_BoxTrickData; // size = 0x8

typedef u16 (*BrokerDesignGetFurnitureProc)(s32 unitX, s32 unitZ);
typedef s32 (*BrokerDesignReportSalesProc)(s32 unitX, s32 unitZ);
typedef struct BrokerDesignClip {
    /* 0x00 */ BrokerDesignGetFurnitureProc getFurniture;
    /* 0x04 */ BrokerDesignReportSalesProc reportSales;
} BrokerDesignClip; // size = 0x8

typedef struct ShrineClip {
    void (*notify)(void);
    s32 playFlag;
} ShrineClip;

typedef struct Clip {
    /* 0x000 */ Clip_BoxTrickData boxTrickData[4];
    /* 0x020 */ s32 unk_020;
    /* 0x024 */ s8 unk_024[0x1C];
    /* 0x040 */ Clip_unk_040* unk_040;
    /* 0x044 */ s8 unk_044[0x1C]; 
    /* 0x060 */ Clip_unk_060* unk_060;
    /* 0x064 */ s8 unk_064[0x4]; 
    /* 0x068 */ Clip_unk_068 unk_068; 
    /* 0x06C */ Clip_unk_06C* unk_06C;
    /* 0x070 */ Clip_unk_070* unk_070;
    /* 0x074 */ Clip_unk_074* unk_074;
    /* 0x078 */ struct WeatherClip* weatherClip;
    /* 0x07C */ Clip_unk_07C* unk_07C; 
    /* 0x080 */ MyRoomClip* myRoomClip;
    /* 0x084 */ s8 unk_084[0x4];
    /* 0x088 */ struct HandoverClip* handoverClip;
    /* 0x08C */ struct StructureClip* structureClip; 
    /* 0x090 */ Clip_unk_090* unk_090;
    /* 0x094 */ struct ToolClip* toolClip;
    /* 0x098 */ BrokerDesignClip* brokerDesignClip;
    /* 0x09C */ Clip_unk_09C* unk_09C;
    /* 0x0A0 */ struct DemoClip* demo_clip;
    /* 0x0A4 */ Clip_unk_0A4* unk_0A4;
    /* 0x0A8 */ Clip_unk_0A8* unk_0A8;
    /* 0x0AC */ void* shopGoodsClip;
    /* 0x0B0 */ void (*make_effect_bg_proc)(struct Game_Play*, s16, s16, xyz_t*);
    /* 0x0B4 */ Clip_unk_0B4* unk_0B4;
    /* 0x0B8 */ Arrange_RoomClip* arrangeRoomClip;
    /* 0x0BC */ struct GaragaraClip* garagaraClip;
    /* 0x0C0 */ struct HatumodeClip* hatumodeClip;
    /* 0x0C4 */ struct ShrineClip* shrineClip;
    /* 0x0C8 */ struct TokyosoClip* tokyosoClip;
    /* 0x0CC */ void* countdownClip; // CountdownClip, declared in ac_countdown.h
    /* 0x0D0 */ Clip_unk_0D0 unk_0D0; 
    /* 0x0D4 */ struct TotakekePerformanceClip* totakekePerformance;
    /* 0x0D8 */ Clip_unk_0D8* unk_0D8; 
    /* 0x0DC */ struct StationClip* stationClip;
    /* 0x0E0 */ struct AnglerFishClip* anglerFishClip;
    /* 0x0E4 */ u8 unk_0E4[0x1C];
} Clip; // size = 0x100

void clip_clear(void);

#endif
