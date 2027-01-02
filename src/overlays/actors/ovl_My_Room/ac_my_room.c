#include "m_item_name.h"
#define aMR_MsgControlOwnerExistItem func_80939350_jp
#define aMR_RegistMoveBg func_809381FC_jp
#define aMR_SetSwitchStepData func_80937FB0_jp
#define aMR_HaniwaSwitchOn func_80937EEC_jp
#include "ac_my_room.h"
#include "libc/stddef.h"
#include "audio.h"
#include "m_bgm.h"
#include "m_malloc.h"
#include "m_std_dma.h"
#include "m_private.h"
#include "m_choice_main.h"
#include "m_cockroach.h"
#include "m_demo.h"
#include "m_msg_main.h"
#include "m_room_type.h"
#include "m_submenu.h"
#include "m_lib.h"
#include "m_field_info.h"
#include "m_player_lib.h"
#include "sys_math.h"
#include "sys_math3d.h"
#include "code_variables.h"
#include "gfx.h"
#include "sys_matrix.h"
extern void* B_8094F478_jp[];
typedef char MyRoomUnallocatedBankOffsetCheck[(offsetof(My_Room, unallocatedBankCount) == 0x4C0) ? 1 : -1];
typedef char MyRoomAllocatedBankOffsetCheck[(offsetof(My_Room, allocatedBankCount) == 0x4C4) ? 1 : -1];

#define aMR_RequestForceOpenDemo func_8093DB4C_jp
#define aMR_SetOpenFtrDemoData func_80941230_jp
#define aMR_RotateY func_8093C540_jp
#define aMR_GokiburiPos_Rotate func_8093E5C8_jp
#define aMR_GokiburiPos_Pull func_8093E608_jp
#define aMR_GokiburiPos_Push func_8093E628_jp
#define aMR_SetBubu func_8093E984_jp
#define aMR_ConvertDirectLevel func_8093EA34_jp
#define aMR_SetRotateSE func_8093EAD0_jp
#define aMR_GetPullSlip func_8093EB10_jp
#define aMR_SetTargetAngle func_8093F854_jp
#define aMR_GetRotateForbidData func_8093F894_jp
#define aMR_TypeChangeByRotate func_8093FCD0_jp
#define aMR_CheckSlidePullJudgeType func_8093EBA4_jp
#define aMR_DecideKurukuruDirect func_8093F7A0_jp
#define aMR_GetDustAngle func_8093C2E0_jp
#define aMR_CheckReserveFlag func_8093C348_jp
#define aMR_CheckFtrAndGoki func_8093B360_jp
#define aMR_GetBitSwitchTable func_80936A60_jp
#define aMR_GetHaniwaStepSaveData func_80936ADC_jp
#define aMR_MiniDiskCommonCt func_80938310_jp
#define aMR_MiniDiskCommonDt func_8093837C_jp
#define aMR_MakeFurnitureActor func_80938B2C_jp
#define aMR_SetFirstScale func_80937BE4_jp
#define aMR_GetBedHeadDirect func_80940304_jp
#define aMR_KeepItem2Fg func_8093B7EC_jp

#define aMR_MakeOneFurniture func_80938A18_jp
#define aMR_MsgControlOwnerNoItem func_8093920C_jp
#define aMR_AllContactCheck func_8093D2FC_jp
#define aMR_SetPullMoveAnime func_8093D400_jp
#define aMR_SetPushMoveAnime func_8093D504_jp
#define aMR_RotatePermission func_8093FAF0_jp
#define aMR_MakeBaseFurnitureCollisionData func_809421FC_jp
#define aMR_PlussPosition func_80942318_jp
#define aMR_MakeFurnitureCollisionData func_809424D8_jp
#define aMR_GetSaveAngle func_80943B4C_jp
#define aMR_CheckControllerNeutral func_80943FF4_jp
#define aMR_FtrPull func_80944080_jp
#define aMR_FtrPush func_809441A0_jp
#define aMR_ftrID2Wpos func_80945E30_jp
#define aMR_DmaFurniture_Common func_8093885C_jp
#define aMR_ContactRange func_8093CD3C_jp
#define aMR_ContactCheck func_8093CF44_jp
#define aMR_JudgeFurnitureMove func_8093CAF8_jp
#define aMR_DrawRegistModel func_80946CFC_jp
#define aMR_DrawUniqueShape func_80946F40_jp
/* GameCube source names, retaining the original N64 linker identities. */
#define aMR_PointDist2 func_8093E204_jp
#define aMR_ClearSwitchSaveData func_8093A6E4_jp
/* Native overlay/ROM-table helpers; no direct GameCube counterpart required. */
#define aMR_InitFurnitureOverlayTables func_80936710_jp
#define aMR_GetFurnitureRomRange func_80937414_jp
#define aMR_DmaFurnitureModel func_809376B4_jp
#define aMR_GetLayerTopFg func_80936A10_jp
#define aMR_ClearBitSwitch func_80936B68_jp
#define aMR_OperateSwitchBit func_80936E74_jp
#define aMR_WeightPossible func_809373C4_jp
#define aMR_SearchFurnitureBankVacancy func_80937578_jp
#define aMR_SearchFreeFurnitureBankIdx func_809375E8_jp
#define aMR_SearchFreeFurnitureActorNumber func_809376F4_jp
#define aMR_CountAppointFurniture func_80937740_jp
#define aMR_CountFurniture func_809377C4_jp
#define aMR_UnitNumber2Position func_80937820_jp
#define aMR_Wpos2PlaceNumber func_80937894_jp
#define aMR_Direct2PlussUnit func_8093795C_jp
#define aMR_GetTypeBPlaceInfo func_809379DC_jp
#define aMR_SetInfoFurnitureTable func_80937ABC_jp
#define aMR_InitHaniwaOnTable func_80937CC0_jp
#define aMR_GetHaniwaSwitchVac func_80937D00_jp
#define aMR_TidyHaniwaOnTable func_80937DB0_jp
#define aMR_ReserveDefaultBgm func_80938534_jp
#define aMR_AllMDSwitchOff func_80938554_jp
#define aMR_Status2MoveBgCollisionScale func_80938614_jp
#define aMR_GetFurnitureBank func_8093893C_jp
#define aMR_GetFurnitureBank2 func_809389AC_jp
#define aMR_InitFurnitureActorExistTable func_80938BE0_jp
#define aMR_GetBankSitu func_80938CE8_jp
#define aMR_GetSceneFurnitureMax func_80938EF0_jp
#define aMR_SecureFurnitureRam func_80938F50_jp
#define aMR_InitFurnitureTable func_80938FD8_jp
#define aMR_MakeIndoorGoki func_8093AC78_jp
#define aMR_MakeGokiburi func_8093B238_jp
#define aMR_LeafStartPos func_8093BA0C_jp
#define aMR_GetFtrShape4Position func_8093C074_jp
#define aMR_GetFtrShapeCenter func_8093C0EC_jp
#define aMR_CheckFtrAndGoki2 func_8093B2D0_jp
#define aMR_GetPlayerDirect func_8093C3B0_jp
#define aMR_Norm2DirectName func_8093C4C0_jp
#define aMR_3DStickNuetral func_8093C9E4_jp
#define aMR_JudgeStickFull func_8093CA1C_jp
#define aMR_PlayerMoveFurniture func_80945DD8_jp
#define aMR_GetWeight func_80937354_jp
#define aMR_PlussWeight func_80937364_jp
#define aMR_MinusWeight func_80937394_jp
#define aMR_CheckFurnitureBankExist func_80937490_jp
#define aMR_GetFtrBankID func_809374C4_jp
#define aMR_BankNo2BankAddress func_809374F4_jp
#define aMR_FtrNo2BankAddress func_80937520_jp
#define aMR_GetLayerPlaceTable func_8093792C_jp
#define aMR_DeleteFurnitureBank func_80937C84_jp
#define aMR_HaniwaOffReport func_80937E70_jp
#define aMR_ClearHaniwaSwitch func_80937EC0_jp
#define aMR_OneMDSwitchOn_TheOtherSwitchOff func_809385E4_jp
#define aMR_GetNowDemoFtr func_8093919C_jp
#define aMR_ChangeDemoFtrStatus func_809391C8_jp
#define aMR_LeafPickuped func_8093B9B4_jp
#define aMR_PickupFtrLayer func_8093B9DC_jp
#define aMR_Ftr2Leaf func_8093BA68_jp
#define aMR_SetLeaf func_8093BA98_jp

/* Original N64 shape values; the later GameCube versions use the same
 * orientations, but their furniture structures and bank limits differ. */
#define aMR_RotateFurnitureCollisionData func_80942444_jp

typedef enum RoomFurnitureShape {
    aFTR_SHAPE_TYPEB_90,
    aFTR_SHAPE_TYPEB_180,
    aFTR_SHAPE_TYPEB_270,
    aFTR_SHAPE_TYPEB_0,
    aFTR_SHAPE_TYPEA,
    aFTR_SHAPE_TYPEC
} RoomFurnitureShape;

typedef enum RoomFurnitureDirection {
    aMR_DIRECT_UP,
    aMR_DIRECT_LEFT,
    aMR_DIRECT_DOWN,
    aMR_DIRECT_RIGHT
} RoomFurnitureDirection;

#define N64_FURNITURE_BANK_MAX 100
#define N64_FURNITURE_CONTIGUOUS_BANK_MAX 35
#define N64_HANIWA_ON_TABLE_NUM 14

enum {
    aFTR_STATE_WAIT_RROTATE = 7,
    aFTR_STATE_WAIT_LROTATE = 8
};

typedef struct RoomContactInfo {
    s32 contact;
    s32 furnitureId;
    s32 direction;
    s32 region;
    f32 ratio;
    f32* normal;
    f32 edgeStart[2];
    f32 edgeEnd[2];
    s32 contactDirection;
} RoomContactInfo;

typedef struct RoomRotateForbid {
    s_xyz left[2];
    s_xyz right[2];
} RoomRotateForbid;

typedef struct RoomFurnitureSize {
    f32 x[2];
    f32 z[2];
    f32 edge[2];
} RoomFurnitureSize;

typedef char RoomFurnitureDimensionsCheck[(sizeof(RoomFurnitureSize) == 0x18) ? 1 : -1];
typedef char RoomEdgeHeightCheck[(offsetof(RoomFurnitureEdge, height) == 0x18) ? 1 : -1];
typedef char RoomEntryTargetCheck[(offsetof(RoomFurnitureEntry, targetPosition) == 0x20) ? 1 : -1];
typedef char RoomContactNormalCheck[(offsetof(RoomContactInfo, normal) == 0x14) ? 1 : -1];
typedef char RoomAnimationBufferCheck[(offsetof(My_Room, animationBuffer) == 0x1D4) ? 1 : -1];
typedef char RoomAnimationKeyframeCheck[(offsetof(My_Room, keyframe) == 0x1D8) ? 1 : -1];
typedef char RoomMoveAngleCheck[(offsetof(My_Room, moveAngle) == 0x2D8) ? 1 : -1];

extern RoomFurnitureSize* D_80947620_jp[];
s32 func_8093F8F4_jp(RoomFurnitureEntry*, s16, s32, s32);
s32 func_8093F9D4_jp(RoomFurnitureEntry*, s16, s32);
extern s16 D_8094CF1C_jp[];
extern s16 D_8094CF24_jp[];
extern xyz_t D_8094D0D0_jp;
extern xyz_t D_8094D0DC_jp;
extern BaseAnimationR D_6000190;
extern BaseAnimationR D_6000098;
extern BaseAnimationR D_6000158;
void func_80938650_jp(RoomFurnitureEntry*, Game*, s32, s32, u16, s32, s16, s16, s16);
void func_8093D1B4_jp(RoomContactInfo*, s16, u8, f32*, Actor*);
void func_809421A8_jp(RoomFurnitureEdge*);
void func_8009E9A4_jp(MessageWindow*);
void func_8009E9F8_jp(MessageWindow*);

void func_809472D0_jp(My_Room*, Game_Play*);
void func_809473D4_jp(My_Room*, Game_Play*);
extern u8 D_8094C060_jp[];
s32 func_80067F50_jp(f32*, f32*, f32*, f32*);
typedef char ContactRegionCheck[(offsetof(RoomContactInfo, region) == 0xC) ? 1 : -1];
typedef char ContactRatioCheck[(offsetof(RoomContactInfo, ratio) == 0x10) ? 1 : -1];
typedef char RoomFrameFlagsCheck[(offsetof(My_Room, frame15) == 0x48C && offsetof(My_Room, frameMod60) == 0x498) ? 1 : -1];

/* Native IDO checks: the save layout, room actor and furniture ABI are unchanged. */
typedef char RoomHomeSizeCheck[(sizeof(mHm_hs_c) == 0xB48) ? 1 : -1];
typedef char RoomHomeSwitchOffsetCheck[(offsetof(mHm_hs_c, furnitureSwitchBits) == 0x28) ? 1 : -1];
typedef char RoomHomeStepOffsetCheck[(offsetof(mHm_hs_c, haniwaStepBits) == 0x438) ? 1 : -1];
typedef char RoomHomeMailboxOffsetCheck[(offsetof(mHm_hs_c, mailbox) == 0x478) ? 1 : -1];
typedef char RoomMsgTimerOffsetCheck[(offsetof(My_Room, msgTimer) == 0x3FC) ? 1 : -1];
typedef char RoomActorSizeCheck[(sizeof(My_Room) == 0x4E0) ? 1 : -1];
typedef char RoomReserveOffsetCheck[(offsetof(My_Room, reservedFurniture) == 0x388) ? 1 : -1];
typedef char RoomRotationFlagCheck[(offsetof(My_Room, allowRotationFlag) == 0x1D0) ? 1 : -1];
typedef char RoomForceDemoFlagCheck[(offsetof(My_Room, forceOpenDemoFlag) == 0x4CE) ? 1 : -1];
typedef char RoomFurnitureSizeCheck[(sizeof(RoomFurnitureEntry) == 0x740) ? 1 : -1];
typedef char RoomFurnitureAngleCheck[(offsetof(RoomFurnitureEntry, angleY) == 0x34) ? 1 : -1];
typedef char RoomFurnitureStateTimerCheck[(offsetof(RoomFurnitureEntry, stateTimer) == 0x728) ? 1 : -1];
typedef char RoomFurnitureLayerCheck[(offsetof(RoomFurnitureEntry, layer) == 0x738) ? 1 : -1];
typedef char RoomFurnitureDistanceCheck[(offsetof(RoomFurnitureEntry, distance) == 0x30) ? 1 : -1];
typedef char RoomFurnitureShortAngleCheck[(offsetof(RoomFurnitureEntry, shortAngleY) == 0x124) ? 1 : -1];
typedef char RoomFurnitureScaleCheck[(offsetof(RoomFurnitureEntry, scale) == 0x714) ? 1 : -1];
typedef char RoomBirthAnimStepCheck[(offsetof(RoomFurnitureEntry, birthAnimStep) == 0x726) ? 1 : -1];
typedef char RoomDustTimerCheck[(offsetof(RoomFurnitureEntry, dustTimer) == 0x73E) ? 1 : -1];
typedef char RoomEmuRequestCheck[(offsetof(My_Room, emuRequestFlag) == 0x47C) ? 1 : -1];
typedef char RoomEmuSlotCheck[(offsetof(My_Room, emuSlot) == 0x488) ? 1 : -1];
typedef char RoomContactDirectionCheck[(offsetof(RoomContactInfo, contactDirection) == 0x28) ? 1 : -1];

extern RoomFurnitureEntry* D_80947560_jp;
s32 func_80937DB0_jp(My_Room*, s32);
RoomFurnitureEntry* aMR_GetNowDemoFtr(My_Room*);
void aMR_ChangeDemoFtrStatus(My_Room*, s16);
s32 func_8009E970_jp(MessageWindow*);
s32 func_8009E990_jp(MessageWindow*);
s32 aMR_HaniwaOffReport(My_Room*, s32);
s32 func_800B26E8_jp(struct Game_Play*);

#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

extern u8* D_80947564_jp;
extern s32 D_80947568_jp;
extern FurnitureActorProfile* B_8094E1F0_jp[FTR_NUM];
extern u8 B_8094F0C0_jp[FTR_NUM];
extern u16* func_8008A3BC_jp(s32, s32);
s32 func_8093678C_jp(u16);
s32 aMR_DmaFurniture_Common(u16, u16, void*, s32);
extern s32 D_8094CA48_jp[];
extern s32 D_8094CA7C_jp[];
u16* aMR_GetLayerTopFg(s16 layer);
void aMR_ClearBitSwitch(RoomFurnitureEntry* entry);
void aMR_OperateSwitchBit(RoomFurnitureEntry* entry);
s32 aMR_WeightPossible(My_Room* room, u8 type);
s32 aMR_SearchFurnitureBankVacancy(void);
s32 aMR_SearchFreeFurnitureBankIdx(void);
s32 aMR_SearchFreeFurnitureActorNumber(void);
s32 aMR_CountAppointFurniture(u16 ftrNo);
s32 aMR_CountFurniture(void);
void aMR_UnitNumber2Position(xyz_t* pos, u8 type, s32 utX, s32 utZ);
s32 aMR_Wpos2PlaceNumber(s32* utX, s32* utZ, xyz_t pos, u8 type);
s32 aMR_Direct2PlussUnit(s32* utX, s32* utZ, s32 direct);
s32 aMR_GetTypeBPlaceInfo(s32* x0, s32* z0, s32* x1, s32* z1, u8 type, xyz_t pos);
void aMR_SetInfoFurnitureTable(u8 type, s32 idx, s32 id, s16 layer);
void aMR_InitHaniwaOnTable(My_Room* room);
s32 aMR_GetHaniwaSwitchVac(My_Room* room);
s32 aMR_TidyHaniwaOnTable(My_Room* room, s32 idx);
void aMR_ReserveDefaultBgm(My_Room* room, RoomFurnitureEntry* entry);
void aMR_AllMDSwitchOff(void);
void aMR_Status2MoveBgCollisionScale(RoomFurnitureEntry* entry, s16 status);
s32 aMR_GetFurnitureBank(u16 id, Game_Play* play, u16 item);
s32 aMR_GetFurnitureBank2(u16 id, Game* game, u16 item);
void aMR_InitFurnitureActorExistTable(void);
void aMR_GetBankSitu(s32* unallocated, s32* allocated, s32* requested);
s32 aMR_GetSceneFurnitureMax(void);
void aMR_SecureFurnitureRam(My_Room* room);
void aMR_InitFurnitureTable(RoomFurnitureEntry* entry, s32 count);
void func_809391F0_jp(My_Room* room);
void func_80939574_jp(My_Room* room);
void func_80939708_jp(My_Room* room);
void func_80939F0C_jp(My_Room* room);
void func_80939F90_jp(My_Room* room);
void func_8093A05C_jp(My_Room* room);
void func_8093A080_jp(My_Room* room);
void func_8093A14C_jp(My_Room* room);
void func_8093A170_jp(My_Room* room);
void func_809391FC_jp(My_Room* room, Game_Play* play);
void func_80939694_jp(My_Room* room, Game_Play* play);
void func_80939C8C_jp(My_Room* room, Game_Play* play);
void func_80939F80_jp(My_Room* room, Game_Play* play);

extern xyz_t D_8094CE6C_jp;
extern xyz_t D_8094CED8_jp;
extern s32 func_8006800C_jp(const f32*, const f32*, const f32*);
void func_80938554_jp(void);
s32 aMR_MakeIndoorGoki(const xyz_t* pos, s16 arg, s16 yaw, Game_Play* play);
void aMR_MakeGokiburi(xyz_t* pos, Game_Play* play, s16 arg);
void aMR_LeafStartPos(xyz_t* pos);
void aMR_GetFtrShape4Position(xyz_t* p0, xyz_t* p1, xyz_t* p2, xyz_t* p3, RoomFurnitureEntry* entry);
void aMR_GetFtrShapeCenter(xyz_t* center, RoomFurnitureEntry* entry);
s32 aMR_CheckFtrAndGoki2(RoomFurnitureEdge* edge, const xyz_t* pos);
s32 aMR_GetPlayerDirect(const f32* normal);
s32 aMR_Norm2DirectName(f32* normal);
s32 aMR_3DStickNuetral(void);
u8 aMR_JudgeStickFull(s32 direct, Game* game);
f32 func_80942174_jp(const xyz_t* p0, const xyz_t* p1);
void func_809457DC_jp(xyz_t* dest, xyz_t pos);
void aMR_PlayerMoveFurniture(s32 id, xyz_t pos);
s32 func_80937740_jp(u16 ftrNo);

extern s32 D_8094CBD0_jp[];
extern s32 D_8094CD80_jp[];
extern Color_RGBA8 D_8094CE10_jp;
extern xyz_t D_FLT_8094D068_jp[];
extern void func_80944DFC_jp(My_Room*,Game_Play*);
extern void func_80943FF4_jp(My_Room*);
extern void func_8093C540_jp(f32*,f32);
void func_8093A068_jp(My_Room* room, Game_Play* play);
void func_8093A158_jp(My_Room* room, Game_Play* play);
s32 func_8093A1DC_jp(s16 state, My_Room* room);
void func_8093A284_jp(My_Room* room);
void func_8093A2E8_jp(My_Room* room);
s32 func_8093A7F4_jp(s32 playerNo);
void func_8093A824_jp(My_Room* room);
void func_8093B044_jp(My_Room* room, Game_Play* play);
void func_80941818_jp(xyz_t* pos, s32 direction);
void aMR_RotateFurnitureCollisionData(RoomFurnitureEdge* edge, f32 amount);
s32 func_80943234_jp(u16 id);
void func_80943AF8_jp(void);
void func_809442CC_jp(RoomFurnitureEntry* entry, My_Room* room, Game_Play* play);
void func_809442E0_jp(RoomFurnitureEntry* entry, My_Room* room, Game_Play* play);
void func_809442F8_jp(RoomFurnitureEntry* entry, My_Room* room, Game_Play* play);
void func_80944310_jp(RoomFurnitureEntry* entry, My_Room* room, Game_Play* play);
void func_80944328_jp(RoomFurnitureEntry* entry, My_Room* room, Game_Play* play);
void func_80944340_jp(RoomFurnitureEntry* entry, My_Room* room, Game_Play* play);
void func_80944D9C_jp(RoomFurnitureEntry* entry, My_Room* room, Game_Play* play);
void func_80944DCC_jp(RoomFurnitureEntry* entry, My_Room* room, Game_Play* play);
void func_809452BC_jp(My_Room* room, Game_Play* play);
void func_809454F0_jp(RoomFurnitureEntry* entry, My_Room* room, Game_Play* play);
void func_80945534_jp(RoomFurnitureEntry* entry, My_Room* room, Game_Play* play);

void My_Room_Actor_ct(Actor* thisx, Game_Play* game_play);
void My_Room_Actor_dt(Actor* thisx, Game_Play* game_play);
void My_Room_Actor_move(Actor* thisx, Game_Play* game_play);
void My_Room_Actor_draw(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile My_Room_Profile = {
    /* */ ACTOR_MY_ROOM,
    /* */ ACTOR_PART_4,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20 | ACTOR_FLAG_20000000,
    /* */ 0x8002,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(My_Room),
    /* */ My_Room_Actor_ct,
    /* */ My_Room_Actor_dt,
    /* */ My_Room_Actor_move,
    /* */ My_Room_Actor_draw,
    /* */ NULL,
};
#endif

void aMR_InitFurnitureOverlayTables(void) {
    extern void* B_8094D320_jp[FTR_NUM];
    s32 i;
    for (i = 0; i < FTR_NUM; i++) {
        B_8094D320_jp[i] = NULL;
        B_8094E1F0_jp[i] = NULL;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093678C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093690C_jp.s")

u16* aMR_GetLayerTopFg(s16 layer) {
    u16* fg;
    if (layer == 0) {
        fg = mFI_BkNumtoUtFGTop(0, 0);
    } else {
        fg = func_8008A3BC_jp(0, 0);
    }
    return fg;
}

u64* aMR_GetBitSwitchTable(void) {
    if ((mFI_GetFieldId() & 0xF000) == 0x6000) {
        s32 index = (mFI_GetFieldId() - 0x6000) & 3;
        return common_data.save.homes[index].furnitureSwitchBits;
    }
    return NULL;
}

u32* aMR_GetHaniwaStepSaveData(s16 layer) {
    if ((mFI_GetFieldId() & 0xF000) == 0x6000) {
        s32 index = (mFI_GetFieldId() - 0x6000) & 3;
        return common_data.save.homes[index].haniwaStepBits[layer];
    }
    return NULL;
}

void aMR_ClearBitSwitch(RoomFurnitureEntry* entry) {
    entry->switchState = FALSE;
    entry->haniwaStep = -1;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80936B7C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80936D30_jp.s")

void aMR_OperateSwitchBit(RoomFurnitureEntry* entry) {
    if (entry->switchState == FALSE) {
        entry->switchState = TRUE;
    } else {
        entry->switchState = FALSE;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80936E98_jp.s")

/* GameCube aMR_SaveOneFtrSwitchData; native item validity and bounds retained. */
void func_80937020_jp(u16 item, s32 x, s32 z, s16 layer, u64* mask) {
    u16 placed;
    s32 id;
    RoomFurnitureEntry* entry;
    extern s32 func_80945ED8_jp(u16*, s32*, s32, s32, s16);
    if (item >= 0x1000 && item < 0x1ECD) {
        func_80945ED8_jp(&placed, &id, x, z, layer);
        if (((placed >= 0x1000 && placed < 0x1ECD) || placed == 0x1F27) &&
            id >= 0 && id < D_80947568_jp) {
            entry = &D_80947560_jp[id];
            if (x > 0 && x < 9 && z > 0 && z < 9 && entry->switchState) {
                *mask |= (u64)1 << ((z * 8 + x - 9) & 63);
            }
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80937140_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80937274_jp.s")

s32 aMR_GetWeight(u8 category) {
    return 1;
}

void aMR_PlussWeight(My_Room* room, RoomFurnitureEntry* entry) {
    room->furnitureCount += aMR_GetWeight(entry->shapeType);
}

void aMR_MinusWeight(My_Room* room, FurnitureActorProfile* profile) {
    room->furnitureCount -= aMR_GetWeight(*(u8*)&profile->unk3E);
}

s32 aMR_WeightPossible(My_Room* room, u8 type) {
    if (aMR_GetWeight(type) + room->furnitureCount <= D_80947568_jp) {
        return TRUE;
    }
    return FALSE;
}

void aMR_GetFurnitureRomRange(RomOffset* start, u32* size, s16 id) {
    FurnitureActorProfile** profileSlot = &B_8094E1F0_jp[id];
    FurnitureActorProfile* profile = *profileSlot;
    if (profile != NULL) {
        RomOffset romStart = profile->objectRomStart;
        RomOffset romEnd = profile->objectRomEnd;
        if (romStart != 0 && romEnd != 0) {
            *start = romStart;
            *size = (u32)(*profileSlot)->objectSegmentEnd - (u32)(*profileSlot)->objectSegmentStart;
            return;
        }
    }
    *start = 0;
    *size = 0;
}

s32 aMR_CheckFurnitureBankExist(u16 objectId) {
    extern u8 B_8094F0C0_jp[];
    s32 loaded = FALSE;

    if (B_8094F0C0_jp[objectId] != 0xFF) {
        return TRUE;
    }
    return loaded;
}

s32 aMR_GetFtrBankID(u16 objectId) {
    extern u8 B_8094F0C0_jp[];
    s32 slot = B_8094F0C0_jp[objectId];

    if (slot == 0xFF) {
        return -1;
    }
    return slot;
}

void* aMR_BankNo2BankAddress(s32 slot) {
    extern void* B_8094F478_jp[];
    void* segment;

    if (slot == -1) {
        segment = NULL;
    } else {
        segment = B_8094F478_jp[slot];
    }
    return segment;
}

void* aMR_FtrNo2BankAddress(u16 objectId) {
    return aMR_BankNo2BankAddress(aMR_GetFtrBankID(objectId));
}

void* func_80937550_jp(u16 objectId) {
    return aMR_FtrNo2BankAddress(objectId);
}

s32 aMR_SearchFurnitureBankVacancy(void) {
    s32 count = 0;
    s32 i;
    for (i = 0; i < FTR_NUM; i++) {
        if (aMR_CheckFurnitureBankExist(i)) {
            count++;
        }
    }
    if (count < common_data.clip.unk_020) {
        return TRUE;
    }
    return FALSE;
}

s32 aMR_SearchFreeFurnitureBankIdx(void) {
    s32 i;
    for (i = 0; i < common_data.clip.unk_020; i++) {
        s32 j;
        s32 count = 0;
        for (j = 0; j < FTR_NUM; j++) {
            if (B_8094F0C0_jp[j] == i) {
                count++;
            }
        }
        if (count == 0) {
            return i;
        }
    }
    return -1;
}

const char RO_STR_8094D140_jp[16] = "../ac_my_room.c";
void aMR_DmaFurnitureModel(void* dst, RomOffset rom, size_t size) {
    if (rom != 0 && dst != NULL && size != 0) {
        DmaMgr_RequestSyncDebug(dst, rom, size, RO_STR_8094D140_jp, 0x838);
    }
}

s32 aMR_SearchFreeFurnitureActorNumber(void) {
    s32 i;
    for (i = 0; i < D_80947568_jp; i++) {
        if (D_80947564_jp[i] == FALSE) {
            return i;
        }
    }
    return -1;
}

s32 aMR_CountAppointFurniture(u16 ftrNo) {
    RoomFurnitureEntry* entry = D_80947560_jp;
    u8* used = D_80947564_jp;
    s32 count = 0;
    s32 i;
    for (i = 0; i < D_80947568_jp; i++) {
        if (used[i] && ftrNo == entry[i].name) {
            count++;
        }
    }
    return count;
}

s32 aMR_CountFurniture(void) {
    RoomFurnitureEntry* entry = D_80947560_jp;
    u8* used = D_80947564_jp;
    s32 i;
    s32 count = 0;
    if (entry != NULL && used != NULL) {
        for (i = 0; i < D_80947568_jp; i++) {
            if (*used) {
                count++;
            }
            used++;
        }
    }
    return count;
}

void aMR_UnitNumber2Position(xyz_t* pos, u8 type, s32 utX, s32 utZ) {
    pos->x = (f32)utX * FI_UT_WORLDSIZE_X_F + FI_UT_WORLDSIZE_HALF_X_F;
    pos->y = 0.0f;
    pos->z = (f32)utZ * FI_UT_WORLDSIZE_X_F + FI_UT_WORLDSIZE_HALF_X_F;
    if (type == aFTR_SHAPE_TYPEC) {
        pos->x += FI_UT_WORLDSIZE_HALF_X_F;
        pos->z += FI_UT_WORLDSIZE_HALF_X_F;
    }
}

s32 aMR_Wpos2PlaceNumber(s32* utX, s32* utZ, xyz_t pos, u8 type) {
    if (type == aFTR_SHAPE_TYPEC) {
        pos.x -= FI_UT_WORLDSIZE_HALF_X_F;
        pos.z -= FI_UT_WORLDSIZE_HALF_X_F;
    }
    *utX = (s32)(pos.x / FI_UT_WORLDSIZE_X_F);
    *utZ = (s32)(pos.z / FI_UT_WORLDSIZE_X_F);
    if (*utX < 16 && *utZ < 16) {
        return TRUE;
    }
    return FALSE;
}

void* aMR_GetLayerPlaceTable(s16 layer) {
    extern void* D_8094C260_jp;
    extern void* D_8094C264_jp;
    void* table;

    if (layer == 0) {
        table = D_8094C260_jp;
    } else {
        table = D_8094C264_jp;
    }
    return table;
}

s32 aMR_Direct2PlussUnit(s32* utX, s32* utZ, s32 direct) {
    switch (direct) {
        case aMR_DIRECT_UP: (*utZ)--; return TRUE;
        case aMR_DIRECT_LEFT: (*utX)--; return TRUE;
        case aMR_DIRECT_DOWN: (*utZ)++; return TRUE;
        case aMR_DIRECT_RIGHT: (*utX)++; return TRUE;
    }
    return FALSE;
}

s32 aMR_GetTypeBPlaceInfo(s32* x0, s32* z0, s32* x1, s32* z1, u8 type, xyz_t pos) {
    *x0 = (s32)(pos.x / 40.0f);
    *z0 = (s32)(pos.z / 40.0f);
    switch (type) {
        case aFTR_SHAPE_TYPEB_90: *x1 = *x0; *z1 = *z0 - 1; return TRUE;
        case aFTR_SHAPE_TYPEB_180: *x1 = *x0 - 1; *z1 = *z0; return TRUE;
        case aFTR_SHAPE_TYPEB_270: *x1 = *x0; *z1 = *z0 + 1; return TRUE;
        case aFTR_SHAPE_TYPEB_0: *x1 = *x0 + 1; *z1 = *z0; return TRUE;
    }
    return FALSE;
}

void aMR_SetInfoFurnitureTable(u8 type, s32 idx, s32 id, s16 layer) {
    u8* table = aMR_GetLayerPlaceTable(layer);
    switch (type) {
        case aFTR_SHAPE_TYPEA: table[idx] = id; break;
        case aFTR_SHAPE_TYPEB_90: table[idx] = id; table[idx - 16] = id; break;
        case aFTR_SHAPE_TYPEB_180: table[idx] = id; table[idx - 1] = id; break;
        case aFTR_SHAPE_TYPEB_270: table[idx] = id; table[idx + 16] = id; break;
        case aFTR_SHAPE_TYPEB_0: table[idx] = id; table[idx + 1] = id; break;
        case aFTR_SHAPE_TYPEC: table[idx] = id; table[idx+1] = id; table[idx+16] = id; table[idx+17] = id; break;
    }
}

void func_80937B84_jp(RoomFurnitureEntry* entry, s32 index) {
    extern u8 D_8094C278_jp[];
    FurnitureActorProfile** profile = &B_8094E1F0_jp[entry->name];

    if ((*profile)->unk38 == 3) {
        entry->shapeType = D_8094C278_jp[index];
        entry->originalShapeType = (*profile)->unk38;
    } else {
        entry->shapeType = (*profile)->unk38;
        entry->originalShapeType = (*profile)->unk38;
    }
}

void aMR_SetFirstScale(RoomFurnitureEntry* entry) {
    extern xyz_t D_8094CA24_jp;
    extern xyz_t D_8094CA30_jp;

    if (entry->state == 5 || entry->state == 15) {
        entry->scale = D_8094CA24_jp;
    } else {
        entry->scale = D_8094CA30_jp;
    }
    /* Both original shape branches initialize the same animation values.
     * The N64 step is 12000, whereas the later GameCube source uses 6000. */
    if (entry->shapeType < 4) {
        entry->birthAnimStep = 12000;
        entry->birthScaleModifier = 0.5f;
    } else {
        entry->birthAnimStep = 12000;
        entry->birthScaleModifier = 0.5f;
    }
    entry->birthAnimCounter = 0;
    entry->dustTimer = 0;
}

void aMR_DeleteFurnitureBank(u16 objectId) {
    extern s32 aMR_CountAppointFurniture(u16);
    extern u8 B_8094F0C0_jp[];

    if (aMR_CountAppointFurniture(objectId) == 0) {
        B_8094F0C0_jp[objectId] = 0xFF;
    }
}

void aMR_InitHaniwaOnTable(My_Room* room) {
    s32* table = room->haniwaOnTable;
    s32 i;
    for (i = 0; i < N64_HANIWA_ON_TABLE_NUM; i++) {
        *table++ = -1;
    }
}

s32 aMR_GetHaniwaSwitchVac(My_Room* room) {
    s32* table = room->haniwaOnTable;
    s32 i;
    for (i = 0; i < N64_HANIWA_ON_TABLE_NUM; i++) {
        if (*table == -1) {
            return i;
        }
        table++;
    }
    return -1;
}

s32 aMR_TidyHaniwaOnTable(My_Room* room, s32 idx) {
    s32* table = room->haniwaOnTable;
    s32 i;
    if (idx >= 0 && idx < N64_HANIWA_ON_TABLE_NUM) {
        if (idx == N64_HANIWA_ON_TABLE_NUM - 1) {
            table[idx] = -1;
        } else {
            for (i = idx; i < N64_HANIWA_ON_TABLE_NUM - 1; i++) {
                table[i] = table[i + 1];
            }
            table[N64_HANIWA_ON_TABLE_NUM - 1] = -1;
        }
        return TRUE;
    }
    return FALSE;
}

s32 aMR_HaniwaOffReport(My_Room* room, s32 id) {
    s32 i;
    s32* slot = room->haniwaOnTable;
    for (i = 0; i < N64_HANIWA_ON_TABLE_NUM; i++, slot++) {
        if (*slot == id) {
            func_80937DB0_jp(room, i);
            return TRUE;
        }
    }
    return FALSE;
}

void aMR_ClearHaniwaSwitch(My_Room* room, FurnitureActor* furniture) {
    furniture->switchChanged = 0;
    furniture->unk_12C = 0;
    aMR_HaniwaOffReport(room, furniture->slot);
}

void aMR_HaniwaSwitchOn(My_Room* room, FurnitureActor* furniture) {
    My_Room* self = room;
    s32 freeIdx = aMR_GetHaniwaSwitchVac(room);
    s32* table = self->haniwaOnTable;

    if (freeIdx == -1) {
        s32 id = table[0];

        if (id >= 0) {
            RoomFurnitureEntry* target = D_80947560_jp + id;

            target->switchChanged = TRUE;
            target->switchState = FALSE;
            aMR_HaniwaOffReport(room, target->slot);

            furniture->switchChanged = TRUE;
            furniture->unk_12C = TRUE;
            table[N64_HANIWA_ON_TABLE_NUM - 1] = furniture->slot;
        }
    } else {
        furniture->switchChanged = TRUE;
        furniture->unk_12C = TRUE;
        table[freeIdx] = furniture->slot;
    }
}

// aMR_SetSwitchStepData
extern void func_80936D30_jp(RoomFurnitureEntry*, s16);
extern void func_80936B7C_jp(RoomFurnitureEntry*, s16);
void aMR_SetSwitchStepData(RoomFurnitureEntry* entry, s16 placed) {
    FurnitureActorProfile* profile = B_8094E1F0_jp[entry->name];
    if (profile != NULL) {
        if (((u16)profile->unk3E >> 5) & 1) {
            My_Room* room = common_data.clip.myRoomClip->room;
            if (room != NULL) {
                if (placed == TRUE) {
                    aMR_HaniwaSwitchOn(room, (FurnitureActor*)entry);
                    func_80936D30_jp(entry, placed);
                    return;
                } else {
                    func_80936B7C_jp(entry, placed);
                    if (entry->switchState) {
                        aMR_HaniwaSwitchOn(room, (FurnitureActor*)entry);
                    }
                    func_80936D30_jp(entry, placed);
                    return;
                }
            }
        } else {
            if (placed == TRUE) {
                entry->switchState = TRUE;
                entry->haniwaStep = -1;
            } else {
                func_80936B7C_jp(entry, placed);
                entry->haniwaStep = -1;
            }
            return;
        }
    }
    entry->switchState = FALSE;
    entry->haniwaStep = 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809380EC_jp.s")

typedef char RoomMoveBgIndexCheck[(offsetof(RoomFurnitureEntry, moveBgIndex) == 0xD0) ? 1 : -1];
typedef char RoomMoveBgRegistrationCheck[(offsetof(RoomFurnitureEntry, bgRegistration) == 0xD4) ? 1 : -1];
typedef char RoomMoveBgContactCheck[(offsetof(RoomFurnitureEntry, bgContact) == 0xFC) ? 1 : -1];
extern u8 D_8094C27C_jp[];
s32 aMR_RegistMoveBg(RoomFurnitureEntry* furniture, FurnitureActorProfile* profile) {
    furniture->moveBgIndex = -1;
    if ((((u16)profile->unk3E >> 4) & 1) == FALSE || mFI_CheckShop() == TRUE || mFI_GetFieldId() == 0x3002) {
        f32 height;
        if (D_8094C27C_jp[furniture->name] == 1) {
            height = profile->height;
        } else {
            height = 100.0f;
        }
        furniture->moveBgIndex =
            mCoBG_RegistMoveBg(furniture->bgRegistration, &furniture->position, &furniture->lastPosition,
                               (s16*)&furniture->shortAngleY, height, NULL,
                               (s32)&furniture->collisionScale, (s32)furniture->bgContact,
                               (s32)&furniture->basePosition, (u8)profile->unk39, 7, 81.0f);
        if (furniture->moveBgIndex != -1) {
            return TRUE;
        } else {
            return FALSE;
        }
    } else {
        return TRUE;
    }
}

void aMR_MiniDiskCommonCt(RoomFurnitureEntry* entry, s16 placed) {
    FurnitureActorProfile* profile = B_8094E1F0_jp[entry->name];
    if (profile != NULL && (((u16)profile->unk3E >> 3) & 1)) {
        if (placed == FALSE) {
            if (entry->switchState == TRUE) {
                entry->haniwaState = 1;
            }
        } else {
            entry->switchChanged = TRUE;
            entry->switchState = FALSE;
        }
    }
}

void aMR_MiniDiskCommonDt(RoomFurnitureEntry* entry, My_Room* room) {
    FurnitureActorProfile* profile = B_8094E1F0_jp[entry->name];
    if (profile != NULL && (((u16)profile->unk3E >> 3) & 1) && entry->switchState == TRUE) {
        mBGMPsComp_delete_ps_room((u8)room->recordIndex, 0);
        mBGMPsComp_MDPlayerPos_delete();
    }
}

void func_809383EC_jp(My_Room* room, RoomFurnitureEntry* entry) {
    if (room->recordActive == 1) {
        if (room->recordPlaying == 0) {
            if (room->recordIndex == -1) {
                room->previousRecordIndex = room->recordIndex;
            } else {
                mBGMPsComp_make_ps_room((u8)room->recordIndex, 0);
                mBGMPsComp_MDPlayerPos_make();
                room->recordPlaying = 1;
                room->activeRecordFurniture = entry;
                room->previousRecordIndex = room->recordIndex;
            }
        } else if (room->recordIndex == -1) {
            mBGMPsComp_delete_ps_room((u8)room->previousRecordIndex, 0);
            mBGMPsComp_MDPlayerPos_delete();
            room->recordPlaying = 0;
            room->activeRecordFurniture = NULL;
            room->previousRecordIndex = room->recordIndex;
        } else {
            mBGMPsComp_delete_ps_room((u8)room->previousRecordIndex, 0);
            mBGMPsComp_MDPlayerPos_delete();
            mBGMPsComp_make_ps_room((u8)room->recordIndex, 0);
            mBGMPsComp_MDPlayerPos_make();
            room->recordPlaying = 1;
            room->activeRecordFurniture = entry;
            room->previousRecordIndex = room->recordIndex;
        }
        room->recordActive = 0;
    }
}

void func_809384F0_jp(My_Room* room, u16 item, RoomFurnitureEntry* entry, s16 mode) {
    if (item >= 0x2A00 && item < 0x2A38) {
        room->recordActive = 1;
        room->recordMode = mode;
        room->recordIndex = item - 0x2980;
        room->recordFurniture = entry;
    }
}

void aMR_ReserveDefaultBgm(My_Room* room, RoomFurnitureEntry* entry) {
    room->recordActive = TRUE;
    room->recordMode = 0;
    room->recordIndex = -1;
    room->recordFurniture = entry;
}

void aMR_AllMDSwitchOff(void) {
    RoomFurnitureEntry* entry = D_80947560_jp;
    u8* used = D_80947564_jp;
    s32 i;
    for (i = 0; i < D_80947568_jp; i++) {
        if (*used) {
            FurnitureActorProfile* profile = B_8094E1F0_jp[entry->name];
            if (profile != NULL && ((u16)profile->unk3E >> 3 & 1)) {
                entry->switchState = FALSE;
                entry->switchChanged = TRUE;
            }
        }
        used++;
        entry++;
    }
}

void aMR_OneMDSwitchOn_TheOtherSwitchOff(RoomFurnitureEntry* entry) {
    extern void aMR_AllMDSwitchOff(void);

    aMR_AllMDSwitchOff();
    entry->switchState = 1;
    entry->switchChanged = 1;
}

void aMR_Status2MoveBgCollisionScale(RoomFurnitureEntry* entry, s16 status) {
    if (status == 15) {
        entry->collisionScale = 0.6f;
    } else {
        entry->collisionScale = 1.0f;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80938650_jp.s")

s32 aMR_DmaFurniture_Common(u16 furniture, u16 item,
                     void* dst, s32 bank) {
    RomOffset rom;
    u32 size;
    FurnitureActorProfile* profile;

    if (dst != NULL) {
        profile = B_8094E1F0_jp[furniture];

        aMR_GetFurnitureRomRange(
            &rom, &size, (s16)furniture);

        if (bank != -1) {
            B_8094F0C0_jp[furniture] = bank;
        }

        if (rom != 0) {
            aMR_DmaFurnitureModel(dst, rom, size);
            return TRUE;
        }

        if (profile->furnitureActorFunctions != NULL &&
            profile->furnitureActorFunctions->furnitureDma
                != NULL) {
            u8* data = aMR_FtrNo2BankAddress(furniture);

            profile->furnitureActorFunctions->furnitureDma(
                item, data);
            return TRUE;
        }
    }

    return FALSE;
}

s32 aMR_GetFurnitureBank(u16 id, Game_Play* play, u16 item) {
    if (aMR_SearchFurnitureBankVacancy()) {
        s32 slot = aMR_SearchFreeFurnitureBankIdx();
        if (slot != -1) {
            void* bank = aMR_BankNo2BankAddress(slot);
            return aMR_DmaFurniture_Common(id, item, bank, slot);
        }
    }
    return FALSE;
}

s32 aMR_GetFurnitureBank2(u16 id, Game* game, u16 item) {
    if (func_8093678C_jp(id)) {
        if (aMR_CheckFurnitureBankExist(id)) {
            return TRUE;
        }
        if (aMR_GetFurnitureBank(id, (Game_Play*)game, item)) {
            return TRUE;
        }
    }
    return FALSE;
}

void aMR_MakeOneFurniture(My_Room* room, u16 item,
                      Game* game, s32 x, s32 z,
                      s16 layer) {
    if (item >= 0x1000 && item < 0x1ECD &&
        aMR_CountFurniture() < D_80947568_jp) {
        s32 slot = aMR_SearchFreeFurnitureActorNumber();
        u16 id = (item - 0x1000) >> 2;

        if (slot != -1) {
            RoomFurnitureEntry* entry =
                &D_80947560_jp[slot];
            u8* used = &D_80947564_jp[slot];

            if (aMR_GetFurnitureBank2(id, game, item)) {
                *used = TRUE;

                func_80938650_jp(entry, game, x, z,
                                  item, slot, 0, layer, 0);

                aMR_PlussWeight(room, entry);
            }
        }
    }
}

void aMR_MakeFurnitureActor(My_Room* room, Game_Play* play, s16 layer) {
    /* Equivalent role to GameCube aMR_MakeOneFurniture; native body pending. */
    extern void func_80938A18_jp(My_Room*, u16, Game*, s32, s32, s16);
    Game* game = (Game*)play;
    u16* fg = aMR_GetLayerTopFg(layer);
    s32 x, z;

    if (fg != NULL) {
        for (z = 0; z < 16; z++) {
            for (x = 0; x < 16; x++) {
                func_80938A18_jp(room, *fg, game, x, z, layer);
                fg++;
            }
        }
    }
}

void aMR_InitFurnitureActorExistTable(void) {
    s32 i;
    for (i = 0; i < D_80947568_jp; i++) {
        D_80947564_jp[i] = FALSE;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80938C24_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80938C74_jp.s")

void aMR_GetBankSitu(s32* unallocated, s32* allocated, s32* requested) {
    *unallocated = 0;
    *allocated = 0;
    if (*requested > N64_FURNITURE_BANK_MAX) {
        *requested = N64_FURNITURE_BANK_MAX;
    }
    if (*requested > N64_FURNITURE_CONTIGUOUS_BANK_MAX) {
        *unallocated = N64_FURNITURE_CONTIGUOUS_BANK_MAX;
    } else {
        *unallocated = *requested;
    }
    if (*unallocated < *requested) {
        *allocated = *requested - *unallocated;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80938D44_jp.s")

s32 aMR_GetSceneFurnitureMax(void) {
    s32 scene = common_data.save.sceneNo;
    s32 i;
    for (i = 0; D_8094CA48_jp[i] != -1; i++) {
        if (scene == D_8094CA48_jp[i]) {
            return D_8094CA7C_jp[i];
        }
    }
    return 3;
}

void aMR_SecureFurnitureRam(My_Room* room) {
    D_80947568_jp = aMR_GetSceneFurnitureMax();
    D_80947560_jp = zelda_malloc(D_80947568_jp * sizeof(RoomFurnitureEntry));
    D_80947564_jp = zelda_malloc(D_80947568_jp);
    if (D_80947560_jp == NULL || D_80947564_jp == NULL) {
        D_80947568_jp = 0;
    }
}

void aMR_InitFurnitureTable(RoomFurnitureEntry* entry, s32 count) {
    if (entry != NULL) {
        s32 i;
        for (i = 0; i < count; i++) {
            bzero(&entry[i], sizeof(RoomFurnitureEntry));
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80939050_jp.s")

RoomFurnitureEntry* aMR_GetNowDemoFtr(My_Room* room) {
    s32 index = room->selectedFurniture;
    return &D_80947560_jp[index];
}

void aMR_ChangeDemoFtrStatus(My_Room* room, s16 interaction) {
    aMR_GetNowDemoFtr(room)->interaction = interaction;
}

void func_809391F0_jp(My_Room* room) {
}

void func_809391FC_jp(My_Room* room, Game_Play* play) {
}

void aMR_MsgControlOwnerNoItem(My_Room* room, Game_Play* play) {
    s32 choice = mChoice_Get_ChoseNum(
        mChoice_Get_base_window_p());

    if (choice != -1) {
        switch (choice) {
            case 0:
                if (mSM_check_open_inventory_itemlist(9, 0)
                    == FALSE) {
                    room->interactionState = 10;

                    func_8009DBA4_jp(
                        mMsg_Get_base_window_p(), 0xA10);

                    func_8009E9F8_jp(
                        mMsg_Get_base_window_p());
                } else {
                    room->interactionState = 7;

                    func_8009E9A4_jp(
                        mMsg_Get_base_window_p());

                    func_8009E9F8_jp(
                        mMsg_Get_base_window_p());
                }
                break;

            default:
                room->interactionState = 10;

                func_8009E9A4_jp(
                    mMsg_Get_base_window_p());

                func_8009E9F8_jp(
                    mMsg_Get_base_window_p());
                break;
        }
    }
}

void func_809392E8_jp(Actor* actor) {
    My_Room* room = (My_Room*)actor;
    s32 index = room->selectedFurniture;
    RoomFurnitureEntry* entry = &D_80947560_jp[index];
    u16 item = entry->item;
    char name[10];
    mIN_copy_name_str(name, item);
    mMsg_Set_item_str(mMsg_Get_base_window_p(), 0, name, 10);
}

void aMR_MsgControlOwnerExistItem(My_Room* room, Game_Play* play) {
    RoomFurnitureEntry* entry;
    s32 choice;
    u16 item;
    s32 index;

    choice = mChoice_Get_ChoseNum(
        mChoice_Get_base_window_p());

    mChoice_Clear_ChoseNum(mChoice_Get_base_window_p());

    if (choice != -1) {
        if (choice == 0) {
            index = mPr_GetPossessionItemIdxWithCond(
                common_data.privateInfo, 0, 0);
            entry = func_8093919C_jp(room);

            if (index != -1) {
                item = entry->item;

                entry->item = 0;
                room->interactionState = 10;
                mPr_SetPossessionItem(
                    common_data.privateInfo, index, item, 0);
                func_8009E9A4_jp(mMsg_Get_base_window_p());
                func_8009E9F8_jp(mMsg_Get_base_window_p());
            } else {
                room->interactionState = 10;
                func_8009DBA4_jp(
                    mMsg_Get_base_window_p(), 0xA0E);
                func_8009E9F8_jp(mMsg_Get_base_window_p());
            }
        } else if (choice == 1) {
            room->interactionState = 10;
            func_8009E9A4_jp(mMsg_Get_base_window_p());
            func_8009E9F8_jp(mMsg_Get_base_window_p());
        } else {
            if (mSM_check_open_inventory_itemlist(9, 0) == FALSE) {
                room->interactionState = 10;
                func_8009DBA4_jp(
                    mMsg_Get_base_window_p(), 0xA10);
                func_8009E9F8_jp(mMsg_Get_base_window_p());
            } else {
                room->interactionState = 14;
                func_8009E9A4_jp(mMsg_Get_base_window_p());
                func_8009E9F8_jp(mMsg_Get_base_window_p());
            }
        }
    }
}

void func_809394F4_jp(My_Room* room, Game_Play* play) {
    if (func_8009E990_jp(mMsg_Get_base_window_p())) {
        room->interactionState = 10;
    }
}

void func_80939534_jp(My_Room* room, Game_Play* play) {
    if (func_8009E990_jp(mMsg_Get_base_window_p())) {
        room->interactionState = 10;
    }
}

void func_80939574_jp(My_Room* room) {
}

void func_80939580_jp(My_Room* room, Game_Play* play) {
    if (mDemo_Check(DEMO_TYPE_REPORT, &room->actor) == FALSE) {
        room->interactionState = 0;
    }
}

void func_809395B8_jp(My_Room* room, Game_Play* play) {
    if (mDemo_CheckDemo() == FALSE) {
        mSM_open_submenu(&play->submenu, 1, 9, 0);
        mChoice_Clear_ChoseNum(mChoice_Get_base_window_p());
        room->interactionState = 8;
    }
}

void func_80939618_jp(My_Room* actor, Game_Play* game) {
    My_Room* room = actor;
    Game_Play* play = game;
    Submenu* submenu = &play->submenu;

    if (submenu->moveProcIndex == 0) {
        if (submenu->unk_E0 != 0) {
            RoomFurnitureEntry* entry = aMR_GetNowDemoFtr(room);

            entry->item = submenu->unk_E0;
        }
        if (func_800B26E8_jp(play)) {
            aMR_ChangeDemoFtrStatus(room, 5);
            room->interactionState = 9;
        }
    }
}

void func_80939694_jp(My_Room* room, Game_Play* play) {
    room->interactionState = 0;
}

void func_809396A4_jp(My_Room* room, Game_Play* play) {
    if (room->furnitureInteraction == 1) {
        s32 index = room->selectedFurniture;
        RoomFurnitureEntry* entry = &D_80947560_jp[index];

        if (entry->interaction == 0) {
            room->furnitureInteraction = 0;
            room->interactionState = 0;
        }
    } else {
        room->interactionState = 0;
        room->selectedFurniture = 0;
    }
}

void func_80939708_jp(My_Room* room) {
}

void func_80939714_jp(My_Room* room, Game_Play* play) {
    if (func_8009E990_jp(mMsg_Get_base_window_p()) || func_8009E970_jp(mMsg_Get_base_window_p())) {
        if (func_800B26E8_jp(play)) {
            aMR_ChangeDemoFtrStatus(room, 5);
            room->interactionState = 9;
        }
    }
}

void func_80939788_jp(My_Room* room, Game_Play* play) {
    if (mDemo_CheckDemo() == FALSE) {
        mSM_open_submenu(&play->submenu, 1, 9, 0);
        mChoice_Clear_ChoseNum(mChoice_Get_base_window_p());
        room->interactionState = 15;
    }
}

void func_809397E8_jp(My_Room* actor, Game_Play* game) {
    My_Room* room = actor;
    Game_Play* play = game;
    Submenu* submenu = &play->submenu;

    if (submenu->moveProcIndex == 0) {
        if (submenu->unk_E0 != 0) {
            RoomFurnitureEntry* entry = aMR_GetNowDemoFtr(room);

            mPr_SetFreePossessionItem(COMMON_GET(privateInfo), entry->item, 0);
            entry->item = submenu->unk_E0;
        }
        if (func_800B26E8_jp(play)) {
            aMR_ChangeDemoFtrStatus(room, 5);
            room->interactionState = 9;
        }
    }
}

void func_80939884_jp(My_Room* room, Game_Play* play) {
    s32 choice = mChoice_Get_ChoseNum(
        mChoice_Get_base_window_p());

    if (choice != -1) {
        switch (choice) {
            case 0:
                if (mSM_check_open_inventory_itemlist(10, 0)
                    == FALSE) {
                    room->interactionState = 26;

                    func_8009DBA4_jp(
                        mMsg_Get_base_window_p(), 0x10BD);

                    func_8009E9F8_jp(
                        mMsg_Get_base_window_p());
                } else {
                    room->interactionState = 23;

                    func_8009E9A4_jp(
                        mMsg_Get_base_window_p());

                    func_8009E9F8_jp(
                        mMsg_Get_base_window_p());
                }
                break;

            default:
                room->interactionState = 26;

                func_8009E9A4_jp(
                    mMsg_Get_base_window_p());

                func_8009E9F8_jp(
                    mMsg_Get_base_window_p());
                break;
        }
    }
}

void func_80939960_jp(Actor* actor) {
    My_Room* room = (My_Room*)actor;
    s32 index = room->selectedFurniture;
    RoomFurnitureEntry* entry = &D_80947560_jp[index];
    u16 item = entry->item;
    char name[10];
    mIN_copy_name_str(name, item);
    mMsg_Set_item_str(mMsg_Get_base_window_p(), 0, name, 10);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809399C8_jp.s")

void func_80939C04_jp(My_Room* room, Game_Play* play) {
    if (func_8009E990_jp(mMsg_Get_base_window_p())) {
        room->interactionState = 26;
    }
}

void func_80939C44_jp(My_Room* room, Game_Play* play) {
    extern void func_8093D9C0_jp(My_Room*, s32);

    if (func_8009E990_jp(mMsg_Get_base_window_p())) {
        room->interactionState = 26;
        func_8093D9C0_jp(room, room->selectedFurniture);
    }
}

void func_80939C8C_jp(My_Room* room, Game_Play* play) {
    room->interactionState = 0;
}

void func_80939C9C_jp(My_Room* room, Game_Play* play) {
    if (mDemo_CheckDemo() == FALSE) {
        mSM_open_submenu(&play->submenu, 1, 10, 0);
        mChoice_Clear_ChoseNum(mChoice_Get_base_window_p());
        room->interactionState = 24;
    }
}

void func_80939CFC_jp(My_Room* room, Game_Play* play) {
    if (mDemo_CheckDemo() == FALSE) {
        mSM_open_submenu(&play->submenu, 1, 10, 0);
        mChoice_Clear_ChoseNum(mChoice_Get_base_window_p());
        room->interactionState = 30;
    }
}

void func_80939D5C_jp(My_Room* actor, Game_Play* game) {
    My_Room* room = actor;
    Game_Play* play = game;
    extern void aMR_OneMDSwitchOn_TheOtherSwitchOff(RoomFurnitureEntry*);
    extern void func_809384F0_jp(My_Room*, u16, RoomFurnitureEntry*, s16);
    extern void func_809383EC_jp(My_Room*, RoomFurnitureEntry*);
    Submenu* submenu = &play->submenu;

    if (submenu->moveProcIndex == 0) {
        if (submenu->unk_E0 != 0) {
            RoomFurnitureEntry* entry = aMR_GetNowDemoFtr(room);

            entry->item = submenu->unk_E0;
            aMR_OneMDSwitchOn_TheOtherSwitchOff(entry);
            func_809384F0_jp(room, entry->item, entry, 0);
            func_809383EC_jp(room, entry);
        }
        aMR_ChangeDemoFtrStatus(room, 5);
        room->interactionState = 25;
    }
}

void func_80939DF4_jp(My_Room* actor, Game_Play* game) {
    My_Room* room = actor;
    Game_Play* play = game;
    extern void aMR_OneMDSwitchOn_TheOtherSwitchOff(RoomFurnitureEntry*);
    extern void func_809384F0_jp(My_Room*, u16, RoomFurnitureEntry*, s16);
    extern void func_809383EC_jp(My_Room*, RoomFurnitureEntry*);
    Submenu* submenu = &play->submenu;

    if (submenu->moveProcIndex == 0) {
        if (submenu->unk_E0 != 0) {
            RoomFurnitureEntry* entry = aMR_GetNowDemoFtr(room);

            mPr_SetFreePossessionItem(COMMON_GET(privateInfo), entry->item, 0);
            entry->item = submenu->unk_E0;
            aMR_OneMDSwitchOn_TheOtherSwitchOff(entry);
            func_809384F0_jp(room, entry->item, entry, 0);
            func_809383EC_jp(room, entry);
        }
        aMR_ChangeDemoFtrStatus(room, 5);
        room->interactionState = 25;
    }
}

void func_80939EA4_jp(My_Room* room, Game_Play* play) {
    if (room->furnitureInteraction == 1) {
        s32 index = room->selectedFurniture;
        RoomFurnitureEntry* entry = &D_80947560_jp[index];

        if (entry->interaction == 0) {
            room->state = 0;
            room->furnitureInteraction = 0;
            room->interactionState = 0;
        }
    } else {
        room->interactionState = 0;
        room->selectedFurniture = 0;
    }
}

void func_80939F0C_jp(My_Room* room) {
}

void func_80939F18_jp(My_Room* room, Game_Play* play) {
    if (func_8009E990_jp(mMsg_Get_base_window_p()) || func_8009E970_jp(mMsg_Get_base_window_p())) {
        aMR_ChangeDemoFtrStatus(room, 5);
        room->interactionState = 25;
    }
}

void func_80939F80_jp(My_Room* room, Game_Play* play) {
    room->interactionState = 0;
}

void func_80939F90_jp(My_Room* room) {
}

void func_80939F9C_jp(My_Room* room, Game_Play* play) {
    extern void func_8009E9A4_jp(MessageWindow*);
    extern void func_8009E9F8_jp(MessageWindow*);
    extern void func_8009E9C0_jp(MessageWindow*);
    s32 choice = mChoice_Get_ChoseNum(mChoice_Get_base_window_p());
    if (choice != -1) {
        if (choice == 0) {
            room->interactionState = 32;
            room->unk_484 = 1;
            func_8009DBA4_jp(mMsg_Get_base_window_p(), 0x17B5);
            func_8009E9F8_jp(mMsg_Get_base_window_p());
            func_8009E9C0_jp(mMsg_Get_base_window_p());
        } else {
            room->interactionState = 0;
            room->emuRequestFlag = FALSE;
            func_8009E9A4_jp(mMsg_Get_base_window_p());
            func_8009E9F8_jp(mMsg_Get_base_window_p());
            func_8009E9C0_jp(mMsg_Get_base_window_p());
        }
    }
}

void func_8093A05C_jp(My_Room* room) {
}

void func_8093A068_jp(My_Room* room, Game_Play* play) {
    room->unk_484 = 1;
    room->interactionState = 0;
}

void func_8093A080_jp(My_Room* room) {
}

void func_8093A08C_jp(My_Room* room, Game_Play* play) {
    extern void func_8009E9A4_jp(MessageWindow*);
    extern void func_8009E9F8_jp(MessageWindow*);
    extern void func_8009E9C0_jp(MessageWindow*);
    s32 choice = mChoice_Get_ChoseNum(mChoice_Get_base_window_p());
    if (choice != -1) {
        if (choice == 0) {
            room->interactionState = 34;
            room->unk_484 = 1;
            func_8009DBA4_jp(mMsg_Get_base_window_p(), 0x17B5);
            func_8009E9F8_jp(mMsg_Get_base_window_p());
            func_8009E9C0_jp(mMsg_Get_base_window_p());
        } else {
            room->interactionState = 0;
            room->emuRequestFlag = FALSE;
            func_8009E9A4_jp(mMsg_Get_base_window_p());
            func_8009E9F8_jp(mMsg_Get_base_window_p());
            func_8009E9C0_jp(mMsg_Get_base_window_p());
        }
    }
}

void func_8093A14C_jp(My_Room* room) {
}

void func_8093A158_jp(My_Room* room, Game_Play* play) {
    room->unk_484 = 1;
    room->interactionState = 0;
}

void func_8093A170_jp(My_Room* room) {
}

void func_8093A17C_jp(My_Room* room, Game_Play* play) {
    extern void func_8009E9A4_jp(MessageWindow*);
    extern void func_8009E9F8_jp(MessageWindow*);

    if (func_8009E990_jp(mMsg_Get_base_window_p())) {
        room->interactionState = 0;
        func_8009E9A4_jp(mMsg_Get_base_window_p());
        func_8009E9F8_jp(mMsg_Get_base_window_p());
        room->unk_4D8 = 0;
    }
}

s32 func_8093A1DC_jp(s16 state, My_Room* room) {
    if (state == 4) {
        if (common_data.save.sceneNo == 6) {
            s32 id = room->selectedFurniture;
            RoomFurnitureEntry* entry = &D_80947560_jp[id];
            s32 offset = (entry->name + id) & 15;
            return 0x2988 + offset;
        }
    } else if (state == 0x1F) {
        s32 index = room->emuGameIndex;
        if (index > 0 && index < 8) {
            return index + 0x2B6A;
        }
        return 0x2B6B;
    }
    return D_8094CBD0_jp[state];
}

void func_8093A284_jp(My_Room* room) {
    mDemo_Set_msg_num(func_8093A1DC_jp(room->interactionState, room));
    mDemo_Set_talk_display_name(0);
    mDemo_Set_camera(1);
    mDemo_Set_ListenAble();
    mDemo_Set_talk_window_color(&D_8094CE10_jp);
    func_8009DBA4_jp(mMsg_Get_base_window_p(), -1);
}

void func_8093A2E8_jp(My_Room* room) {
    mDemo_Set_msg_num(func_8093A1DC_jp(room->interactionState, room));
    mDemo_Set_ListenAble();
    mDemo_Set_use_zoom_sound(D_8094CD80_jp[room->interactionState] & 1);
    mDemo_Set_talk_window_color(&D_8094CE10_jp);
    func_8009DBA4_jp(mMsg_Get_base_window_p(), -1);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093A364_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093A530_jp.s")

void aMR_ClearSwitchSaveData(void) {
    extern u64* aMR_GetBitSwitchTable(void);
    u64* bits = aMR_GetBitSwitchTable();
    if (bits != NULL) {
        bits[0] = 0;
        bits[1] = 0;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093A728_jp.s")

void func_8093A79C_jp(void) {
    extern void* func_8093A728_jp(void);

    sAdo_SetRhythmInfo(func_8093A728_jp());
}

void func_8093A7C4_jp(void) {
    extern void* func_8093A728_jp(void);
    void* rhythm = func_8093A728_jp();

    if (rhythm != NULL) {
        sAdo_GetRhythmInfo(rhythm);
    }
}

s32 func_8093A7F4_jp(s32 playerNo) {
    s32 result = FALSE;

    if (common_data.unk_10001 == TRUE) {
        result = TRUE;
    } else {
        result = FALSE;
    }
    return result;
}

void func_8093A824_jp(My_Room* room) {
    s32 playerNo = common_data.playerNumber;
    room->shopFlag = FALSE;
    room->unk_478 = FALSE;
    if (mFI_CheckShop() == TRUE || mFI_GetFieldId() == 0x3002) {
        room->shopFlag = TRUE;
    }
    if (func_8093A7F4_jp(playerNo)) {
        room->unk_478 = TRUE;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093A89C_jp.s")

s32 aMR_MakeIndoorGoki(const xyz_t* pos, s16 arg, s16 yaw, Game_Play* play) {
    if (Actor_info_make_actor(&play->actorInfo, play, 0x87, pos->x, pos->y, pos->z,
                              0, yaw, 0, -1, -1, -1, 0, arg, -1, -1) != NULL) {
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093AD18_jp.s")

extern s32 func_800B2B08_jp(Game_Play*, f32, s16, s32);

void func_8093AFA4_jp(My_Room* room, Game_Play* play) {
    s8 shocked = common_data.gokiShockedFlag;
    u8 fieldType = common_data.unk_10001;

    if (room->pendingGokiShock) {
        if (shocked == FALSE && fieldType == 1) {
            if ((mPlib_get_player_actor_main_index(
                     (Game_Play*)gamePT) == 0x61) == FALSE) {
                func_800B2B08_jp((Game_Play*)gamePT,
                                 10.0f, -0x8000, 0);
                return;
            }

            common_data.gokiShockedFlag = TRUE;
            room->pendingGokiShock = FALSE;
        }
    }
}

void func_8093B044_jp(My_Room* room, Game_Play* play) {
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093B054_jp.s")

void aMR_MakeGokiburi(xyz_t* pos, Game_Play* play, s16 arg) {
    if (mCkRh_NowSceneGokiFamilyCount() > 0 && mCkRh_GetCanLookGokiCount() < 3 &&
        aMR_MakeIndoorGoki(pos, arg, 0, play)) {
        mCkRh_CalcCanLookGokiCount(1);
        mCkRh_MinusGokiN_NowRoom(1);
    }
}

void func_8093B2A8_jp(void) {
    mCkRh_PlussGokiN_NowRoom(mCkRh_GetCanLookGokiCount());
}

s32 aMR_CheckFtrAndGoki2(RoomFurnitureEdge* edge, const xyz_t* pos) {
    f32 checkPos[2];
    s32 i;
    checkPos[0] = pos->x;
    checkPos[1] = pos->z;
    for (i = 0; i < 4; i++) {
        if (func_8006800C_jp(edge[i].start, checkPos, edge[i].normal)) {
            return FALSE;
        }
    }
    return TRUE;
}

void aMR_CheckFtrAndGoki(Actor* room, RoomFurnitureEntry* entry, Game_Play* play) {
    Actor* actor = play->actorInfo.actorLists[4].head;
    s32 count = 0;
    while (actor != NULL) {
        if (actor->name == ACTOR_HOUSE_GOKI) {
            if (aMR_CheckFtrAndGoki2(entry->edgeCollision, &actor->world.pos)) {
                actor->params = 2;
            }
            count++;
            if (count >= 3) {
                break;
            }
        }
        actor = actor->next;
    }
}

void func_8093B3F4_jp(u8* melody) {
    mRmTp_MakeMelodyData();
}

u8* func_8093B418_jp(Actor* actor) {
    return mRmTp_GetMelodyData();
}

void func_8093B43C_jp(FurnitureActor* furniture, Actor* actor, u8 track) {
    if (furniture->switchChanged != 0) {
        sAdo_FurnitureInst((s32)furniture, track, (s32)func_8093B418_jp(actor), &furniture->soundPosition);
    }
    sAdo_FurnitureInstPos((s32)furniture, &furniture->soundPosition);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093B498_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/My_Room_Actor_ct.s")

void func_8093B6F4_jp(My_Room* room) {
    My_Room* self = room;
    s32 i;

    if (room->allocatedBankCount != 0) {
        for (i = 0; i < self->allocatedBankCount; i++) {
            s32 slot = room->unallocatedBankCount + i;
            zelda_free(B_8094F478_jp[slot]);
        }
    }
}

void func_8093B778_jp(My_Room* room) {
    extern u8* D_80947564_jp;
    extern void func_8093690C_jp(void);
    extern void func_8093B6F4_jp(My_Room*);
    RoomFurnitureEntry* entries = D_80947560_jp;

    if (entries != NULL) {
        zelda_free(entries);
    }
    if (D_80947564_jp != NULL) {
        zelda_free(D_80947564_jp);
    }
    if (room->roomBuffer != NULL) {
        zelda_free(room->roomBuffer);
    }
    func_8093690C_jp();
    func_8093B6F4_jp(room);
}

void aMR_KeepItem2Fg(RoomFurnitureEntry* entry) {
    u16* fg;
    s32 x, z;
    if (entry->item != 0) {
        fg = aMR_GetLayerTopFg(1);
        if (fg != NULL) {
            if (aMR_Wpos2PlaceNumber(&x, &z, entry->position, entry->shapeType)) {
                s32 index = z * 16 + x;
                fg[index] = entry->item;
                entry->item = 0;
            }
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093B88C_jp.s")

void aMR_LeafPickuped(void) {
    MyRoomClip* clip = COMMON_GET(clip.myRoomClip);
    My_Room* room;

    if (clip != NULL) {
        room = clip->room;
        if (room != NULL) {
            room->leafPickupFlag = 0;
        }
    }
}

s16 aMR_PickupFtrLayer(void) {
    MyRoomClip* clip = COMMON_GET(clip.myRoomClip);
    My_Room* room;

    if (clip != NULL) {
        room = clip->room;
        if (room != NULL) {
            return room->leafLayer;
        }
    }
    return 0;
}

void aMR_LeafStartPos(xyz_t* pos) {
    MyRoomClip* clip;
    My_Room* room;
    *pos = D_8094CE6C_jp;
    clip = COMMON_GET(clip.myRoomClip);
    if (clip != NULL) {
        room = clip->room;
        if (room != NULL) {
            *pos = room->leafPos;
        }
    }
}

s32 aMR_Ftr2Leaf(void) {
    MyRoomClip* clip = COMMON_GET(clip.myRoomClip);
    My_Room* room;

    if (clip != NULL) {
        room = clip->room;
        if (room != NULL) {
            return room->pickingUpFlag;
        }
    }
    return 0;
}

s32 aMR_SetLeaf(xyz_t* pos, f32 angle) {
    MyRoomClip* clip = COMMON_GET(clip.myRoomClip);
    My_Room* room;

    if (clip != NULL && (room = clip->room) != NULL) {
        if (room->unk_358 == 0) {
            room->unk_35C = *pos;
            room->unk_368 = angle;
            room->unk_358 = 1;
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

void My_Room_Actor_dt(Actor* thisx, Game_Play* play) {
    extern void func_80937140_jp(void);
    extern void func_80936E98_jp(void);
    extern void func_8093B88C_jp(My_Room*, Game_Play*);
    My_Room* room = (My_Room*)thisx;

    func_80937140_jp();
    func_80936E98_jp();
    func_8093B88C_jp(room, play);
    func_8093B778_jp(room);
    common_data.clip.myRoomClip = NULL;
    func_8093A7C4_jp();
    func_8093B2A8_jp();
}

extern u8 D_13AB000[];
extern u8 tol_umb_04_pal[];
extern u8 D_6000000[];

const char RO_STR_8094D160_jp[] = "../ac_my_room.c";

/* GameCube aMR_RedmaFtrBank; retain the native N64 animation DMA. */
#define aMR_RedmaFtrBank func_8093BB5C_jp
void aMR_RedmaFtrBank(void) {
    s32 i;
    u8* bankIndex;
    MyRoomClip* clip = common_data.clip.myRoomClip;

    if (clip != NULL) {
        My_Room* room = clip->room;
        if (room != NULL) {
            DmaMgr_RequestSyncDebug(
                room->animationBuffer,
                (RomOffset)D_13AB000,
                (u32)tol_umb_04_pal - (u32)D_6000000,
                RO_STR_8094D160_jp,
                0x1347);
        }
    }

    for (i = 0, bankIndex = B_8094F0C0_jp;
         i < FTR_NUM;
         i++, bankIndex++) {
        u16 item = 0x1000 + i * 4;
        if (*bankIndex != 0xFF) {
            void* bank = aMR_BankNo2BankAddress(*bankIndex);

            aMR_DmaFurniture_Common(i, item, bank, -1);
        }
    }
}

void func_8093BC30_jp(My_Room* room, s32 gameIndex) {
    if (room->emuRequestFlag == FALSE && func_8009E970_jp(mMsg_Get_base_window_p())) {
        room->emuRequestFlag = TRUE;
        room->emuGameIndex = gameIndex;
        room->unk_484 = FALSE;
        room->emuSlot = 0;
        room->interactionState = 31;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093BC94_jp.s")

void func_8093BD60_jp(FurnitureActor* furniture, My_Room* room, Game_Play* play, s32 arg) {
    extern void func_8093BC94_jp(My_Room*, s32);
    extern void func_8093BC30_jp(My_Room*, s32);

    if (furniture->switchChanged != 0) {
        if (arg == 0) {
            func_8093BC94_jp(room, 0);
        } else {
            func_8093BC30_jp(room, arg);
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093BDB4_jp.s")

s32 func_8093BEB4_jp(xyz_t* pos) {
    u16* fg = mFI_GetUnitFG(*pos);

    if (fg != NULL &&
        ((*fg >= 0x1000 && *fg <= 0x1ECC) ||
         *fg == 0x1F27)) {
        s32 unitX;
        s32 unitZ;

        if (mFI_Wpos2UtNum(&unitX, &unitZ, *pos) &&
            common_data.clip.myRoomClip != NULL) {
            u16 item;
            s32 id;

            if (common_data.clip.myRoomClip->getFurniture(
                    &item, &id, unitX & 0xF,
                    unitZ & 0xF, 0)) {
                RoomFurnitureEntry* entry =
                    D_80947560_jp + id;
                FurnitureActorProfile* profile =
                    B_8094E1F0_jp[entry->name];

                if (profile != NULL &&
                    (((u16)profile->unk3E >> 4) & 1) == FALSE &&
                    aMR_CheckFtrAndGoki2(
                        entry->edgeCollision, pos)) {
                    return TRUE;
                }
            }
        }
    }

    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093BFF4_jp.s")

void aMR_GetFtrShape4Position(xyz_t* p0, xyz_t* p1, xyz_t* p2, xyz_t* p3, RoomFurnitureEntry* entry) {
    p0->x = entry->edgeCollision[0].start[0];
    p0->y = entry->position.y;
    p0->z = entry->edgeCollision[0].start[1];
    p1->x = entry->edgeCollision[1].start[0];
    p1->y = entry->position.y;
    p1->z = entry->edgeCollision[1].start[1];
    p2->x = entry->edgeCollision[2].start[0];
    p2->y = entry->position.y;
    p2->z = entry->edgeCollision[2].start[1];
    p3->x = entry->edgeCollision[3].start[0];
    p3->y = entry->position.y;
    p3->z = entry->edgeCollision[3].start[1];
}

void aMR_GetFtrShapeCenter(xyz_t* center, RoomFurnitureEntry* entry) {
    xyz_t p[4];
    *center = D_8094CED8_jp;
    aMR_GetFtrShape4Position(&p[0], &p[1], &p[2], &p[3], entry);
    center->x = (p[0].x + p[2].x) * 0.5f;
    center->y = entry->position.y;
    center->z = (p[0].z + p[2].z) * 0.5f;
}

/* Derive four dust-effect positions from the furniture footprint and center. */
#define aMR_GetDust4Position func_8093C188_jp
void aMR_GetDust4Position(xyz_t* p0, xyz_t* p1, xyz_t* p2, xyz_t* p3,
                       xyz_t* center, RoomFurnitureEntry* entry) {
    xyz_t a, b, c, d;

    aMR_GetFtrShapeCenter(center, entry);
    aMR_GetFtrShape4Position(&a, &b, &c, &d, entry);
    p0->x = center->x + (a.x - center->x) * 0.6f;
    p0->y = a.y;
    p0->z = center->z + (a.z - center->z) + 3.5f;
    p1->x = center->x + (b.x - center->x) * 0.6f;
    p1->y = b.y;
    p1->z = center->z + (b.z - center->z) + 3.5f;
    p2->x = center->x + (c.x - center->x) * 0.6f;
    p2->y = c.y;
    p2->z = center->z + (c.z - center->z) + 3.5f;
    p3->x = center->x + (d.x - center->x) * 0.6f;
    p3->y = d.y;
    p3->z = center->z + (d.z - center->z) + 3.5f;
}

s16 aMR_GetDustAngle(xyz_t* vec) {
    if (vec->x > 0.0f) {
        if (vec->z > 0.0f) {
            return 0x2000;
        } else {
            return 0x6000;
        }
    } else {
        if (vec->z > 0.0f) {
            return -0x4000;
        } else {
            return -0x6000;
        }
    }
}

s32 aMR_CheckReserveFlag(My_Room* room, s32 flag) {
    s32 i;
    for (i = 0; i < 3; i++) {
        if (room->reservedFurniture[i].existFlag == flag) {
            return TRUE;
        }
    }
    return FALSE;
}

void func_8093C380_jp(xyz_t position) {
    sAdo_OngenTrgStart(0x58, &position);
}

s32 aMR_GetPlayerDirect(const f32* normal) {
    if (normal[0] > 0.707106f) return aMR_DIRECT_LEFT;
    if (normal[0] < -0.707106f) return aMR_DIRECT_RIGHT;
    if (normal[1] > 0.707106f) return aMR_DIRECT_UP;
    if (normal[1] < -0.707106f) return aMR_DIRECT_DOWN;
    return aMR_DIRECT_UP;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093C430_jp.s")

s32 aMR_Norm2DirectName(f32* normal) {
    if (normal[0] > 0.707106f) return aMR_DIRECT_RIGHT;
    if (normal[0] <= -0.707106f) return aMR_DIRECT_LEFT;
    if (normal[1] > 0.707106f) return aMR_DIRECT_DOWN;
    if (normal[1] <= -0.707106f) return aMR_DIRECT_UP;
    return aMR_DIRECT_UP;
}

void aMR_RotateY(f32* pos, f32 rad) {
    f32 p[2];
    f32 cos;
    f32 sin;

    cos = cosf_table(rad);
    sin = sinf_table(rad);
    p[0] = pos[0];
    p[1] = pos[1];
    pos[0] = p[0] * cos + p[1] * sin;
    pos[1] = -p[0] * sin + p[1] * cos;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093C5C0_jp.s")

typedef struct RoomStickCenter {
    f32 xz[2];
} RoomStickCenter;

extern RoomStickCenter D_8094CEE4_jp;
extern f32 D_FLT_8094CEEC_jp[4][2];
extern s32 func_8006818C_jp(f32*, f32*, f32*, f32*, f32*, f32);
extern f32 func_800674B0_jp(f32*, f32*);

#define aMR_Get3dDirectStatus func_8093C7E0_jp

s32 aMR_Get3dDirectStatus(s32 direct) {
    f32 point[2];
    f32 vec[2];
    f32 cross0[2];
    f32 cross1[2];
    RoomStickCenter center = D_8094CEE4_jp;

    if (direct >= 0 && direct < 4) {
        point[0] = D_FLT_8094CEEC_jp[direct][0] * 0.8f;
        point[1] = D_FLT_8094CEEC_jp[direct][1] * 0.8f;
        vec[0] = -D_FLT_8094CEEC_jp[direct][1];
        vec[1] = D_FLT_8094CEEC_jp[direct][0];

        if (func_8006818C_jp(cross0, cross1, point, vec, center.xz, 1.0f)) {
            f32 player[2];
            f32 v0[2];
            f32 v1[2];
            f32 v2[2];
            f32 m0;
            f32 m1;

            player[0] = gamePT->controller.moveX;
            player[1] = gamePT->controller.moveY;

            v0[0] = center.xz[0] - player[0];
            v0[1] = center.xz[1] - player[1];
            v1[0] = 2.0f * cross1[0] - player[0];
            v1[1] = 2.0f * cross1[1] - player[1];
            v2[0] = 2.0f * cross0[0] - player[0];
            v2[1] = 2.0f * cross0[1] - player[1];

            m0 = func_800674B0_jp(v0, v1) * func_800674B0_jp(v0, v2);
            m1 = func_800674B0_jp(v1, v2) * func_800674B0_jp(v1, v0);

            if (m0 <= 0.0f && m1 <= 0.0f) {
                if (gamePT->controller.moveR >= 0.8f) {
                    return 1;
                } else {
                    return 0;
                }
            }
            if (gamePT->controller.moveR <= 0.1f) {
                return 0;
            }
        }
    }
    return 2;
}

s32 aMR_3DStickNuetral(void) {
    if (gamePT->controller.moveR < 0.1f) {
        return TRUE;
    }
    return FALSE;
}

u8 aMR_JudgeStickFull(s32 direct, Game* game) {
    if (gamePT->controller.moveR >= 0.8f) {
        f32 x = gamePT->controller.moveX;
        f32 z = gamePT->controller.moveY;
        switch (direct) {
            case aMR_DIRECT_UP: if (z > 0.8f) return TRUE; break;
            case aMR_DIRECT_LEFT: if (x < -0.8f) return TRUE; break;
            case aMR_DIRECT_DOWN: if (z < -0.8f) return TRUE; break;
            case aMR_DIRECT_RIGHT: if (x > 0.8f) return TRUE; break;
            default: return FALSE;
        }
    }
    return FALSE;
}

s32 aMR_JudgeFurnitureMove(u8 shape, s32 idx) {
    u16* fg = aMR_GetLayerTopFg(0);
    u8* table = D_8094C060_jp;

    switch (shape) {
        case aFTR_SHAPE_TYPEA:
            if (table[idx] == 200 && fg[idx] == 0) {
                return TRUE;
            }
            break;

        case aFTR_SHAPE_TYPEB_90:
            if (table[idx] == 200 &&
                table[idx - 16] == 200 &&
                fg[idx] == 0 &&
                fg[idx - 16] == 0) {
                return TRUE;
            }
            break;

        case aFTR_SHAPE_TYPEB_180:
            if (table[idx] == 200 &&
                table[idx - 1] == 200 &&
                fg[idx] == 0 &&
                fg[idx - 1] == 0) {
                return TRUE;
            }
            break;

        case aFTR_SHAPE_TYPEB_270:
            if (table[idx] == 200 &&
                table[idx + 16] == 200 &&
                fg[idx] == 0 &&
                fg[idx + 16] == 0) {
                return TRUE;
            }
            break;

        case aFTR_SHAPE_TYPEB_0:
            if (table[idx] == 200 &&
                table[idx + 1] == 200 &&
                fg[idx] == 0 &&
                fg[idx + 1] == 0) {
                return TRUE;
            }
            /* fall through: original type-B east check continues into type C. */

        case aFTR_SHAPE_TYPEC:
            if (table[idx] == 200 &&
                table[idx + 1] == 200 &&
                table[idx + 16] == 200 &&
                table[idx + 17] == 200 &&
                fg[idx] == 0 &&
                fg[idx + 1] == 0 &&
                fg[idx + 16] == 0 &&
                fg[idx + 17] == 0) {
                return TRUE;
            }
            break;
    }

    return FALSE;
}

void aMR_ContactRange(RoomContactInfo* contact,
                      f32* start, f32* end,
                      f32 edgeRatio, f32* point) {
    f32 nearest[2];
    f32 delta[2];
    f32 ratio = 0.0f;

    delta[0] = end[0] - start[0];
    delta[1] = end[1] - start[1];

    if (func_80067F50_jp(nearest, start, end, point)) {
        if (delta[0] != 0.0f) {
            ratio = (nearest[0] - start[0]) / delta[0];
        } else if (delta[1] != 0.0f) {
            ratio = (nearest[1] - start[1]) / delta[1];
        }

        contact->ratio = ratio;

        if (ratio < edgeRatio) {
            contact->region = 1;
        } else if (ratio > 1.0f - edgeRatio) {
            contact->region = 0;
        } else {
            contact->region = 2;
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093CE38_jp.s")

typedef struct {
    f32 values[2];
} RoomContactVec;

extern RoomContactVec D_8094CF14_jp;
extern s32 func_80068808_jp(f32*, f32*, f32*);
extern s32 func_8006811C_jp(f32*, f32*, f32*, f32*, f32*);
extern f32 func_80067D98_jp(f32*, f32*, u8);
extern s32 func_8093CE38_jp(RoomFurnitureEntry*, RoomContactInfo*);

s32 aMR_ContactCheck(s32 ftrID, RoomFurnitureEntry* ftr_actor, RoomContactInfo* contact_info, Actor* player,
                     f32* point_xz) {
    RoomFurnitureEdge* ftr_col = ftr_actor->edgeCollision;

    /* Native move-background contact side count at entry + 0x110. */
    if (*(s32*)&ftr_actor->bgContact[0x14] != 0) {
        s32 i;

        for (i = 0; i < 4; i++) {
            f32* start_xz = ftr_col[i].start;
            f32* end_xz = ftr_col[i].end;
            f32* norm = ftr_col[i].normal;
            f32 edgeContactRatio = ftr_col[i].edgeContactRatio;
            f32 dist;

            if (ftr_actor->distance <= 100.0f && func_80068808_jp(start_xz, end_xz, point_xz)) {
                func_8006811C_jp(&dist, start_xz, end_xz, norm, point_xz);

                if (dist < 20.5f) {
                    RoomContactVec vec = D_8094CF14_jp;
                    f32 angle;

                    aMR_RotateY(vec.values, player->shape.rot.y * 9.587380191e-05f);
                    /* The original ABS expression evaluates the angle helper twice. */
                    angle = func_80067D98_jp(norm, vec.values, 1) >= 0.0f
                                ? func_80067D98_jp(norm, vec.values, 1)
                                : -func_80067D98_jp(norm, vec.values, 1);

                    if (angle < 60.0f) {
                        aMR_ContactRange(contact_info, start_xz, end_xz, edgeContactRatio, point_xz);
                        contact_info->contact = TRUE;
                        contact_info->furnitureId = ftrID;
                        contact_info->normal = norm;
                        contact_info->direction = aMR_Norm2DirectName(norm);
                        contact_info->edgeStart[0] = start_xz[0];
                        contact_info->edgeStart[1] = start_xz[1];
                        contact_info->edgeEnd[0] = end_xz[0];
                        contact_info->edgeEnd[1] = end_xz[1];
                        contact_info->contactDirection = func_8093CE38_jp(ftr_actor, contact_info);
                        return TRUE;
                    }
                }
            }
        }
    }

    return FALSE;
}

void func_8093D1B4_jp(RoomContactInfo* contact,
                      s16 layer, u8 action,
                      f32* point, Actor* player) {
    RoomFurnitureEntry* entry = D_80947560_jp;
    u8* used = D_80947564_jp;
    s32 i;

    for (i = 0; i < D_80947568_jp; i++) {
        if (*used) {
            u16 name = entry->name;
            FurnitureActorProfile* profile =
                B_8094E1F0_jp[name];

            if (profile != NULL && entry->layer == layer) {
                if (action == 0) {
                    if (*(u8*)&profile->unk3C == 0) {
                        aMR_ContactCheck(i, entry, contact,
                                         player, point);
                    }
                } else if ((*(u8*)&profile->unk3C & action) != 0) {
                    aMR_ContactCheck(i, entry, contact,
                                     player, point);
                }
            }
        }

        entry++;
        used++;
    }
}

void aMR_AllContactCheck(My_Room* room,
                      RoomContactInfo* lower,
                      RoomContactInfo* upper,
                      Actor* player) {
    f32 point[2];

    lower->furnitureId = 0;
    lower->contact = FALSE;

    point[0] = player->world.pos.x;
    point[1] = player->world.pos.z;

    upper->furnitureId = 0;
    upper->contact = FALSE;

    func_8093D1B4_jp(lower, 0, 0, point, player);
    func_8093D1B4_jp(lower, 0, 7, point, player);
    func_8093D1B4_jp(lower, 0, 24, point, player);

    if (lower->contact == TRUE) {
        func_8093D1B4_jp(upper, 1, 0, point, player);
        func_8093D1B4_jp(upper, 1, 7, point, player);
        func_8093D1B4_jp(upper, 1, 24, point, player);
    }
}

void aMR_SetPullMoveAnime(RoomFurnitureEntry* entry,
                      Game* game, My_Room* room,
                      RoomContactInfo* contact) {
    SkeletonInfoR* keyframe = &room->keyframe;
    xyz_t* position = &entry->position;

    room->moveAngle =
        D_8094CF1C_jp[aMR_GetPlayerDirect(contact->normal)];

    SegmentBaseAddress[6] =
        (uintptr_t)room->animationBuffer - 0x80000000U;

    cKF_SkeletonInfo_R_init_standard_stop(
        keyframe, Lib_SegmentedToVirtual(&D_6000190), NULL);

    cKF_SkeletonInfo_R_play(keyframe);

    cKF_SkeletonInfo_R_Animation_Set_base_shape_trs(
        keyframe, 0.0f, 0.0f, 0.0f, 0, 0, 0);

    cKF_SkeletonInfo_R_AnimationMove_ct_base(
        position, position, 0, 0, 0.0f, keyframe, TRUE);

    cKF_SkeletonInfo_R_init_standard_stop_morph(
        keyframe, Lib_SegmentedToVirtual(&D_6000098),
        NULL, -3.0f);

    cKF_SkeletonInfo_R_play(keyframe);
}

void aMR_SetPushMoveAnime(RoomFurnitureEntry* entry,
                      Game* game, My_Room* room,
                      RoomContactInfo* contact) {
    SkeletonInfoR* keyframe = &room->keyframe;
    xyz_t* position = &entry->position;

    room->moveAngle =
        D_8094CF24_jp[aMR_GetPlayerDirect(contact->normal)];

    SegmentBaseAddress[6] =
        (uintptr_t)room->animationBuffer - 0x80000000U;

    cKF_SkeletonInfo_R_init_standard_stop(
        keyframe, Lib_SegmentedToVirtual(&D_6000190), NULL);

    cKF_SkeletonInfo_R_play(keyframe);

    cKF_SkeletonInfo_R_Animation_Set_base_shape_trs(
        keyframe, 0.0f, 0.0f, 0.0f, 0, 0, 0);

    cKF_SkeletonInfo_R_AnimationMove_ct_base(
        position, position, 0, 0, 0.0f, keyframe, TRUE);

    cKF_SkeletonInfo_R_init_standard_stop(
        keyframe, Lib_SegmentedToVirtual(&D_6000158), NULL);

    cKF_SkeletonInfo_R_play(keyframe);
}

/* GameCube: aMR_SelectNicePoint. */
s32 func_8093D604_jp(f32* nice_point, xyz_t player_pos, f32* start_xz,
                         f32* end_xz, RoomContactInfo* contact_info) {
    f32 diff[2];
    f32 contact_percent;
    diff[0] = end_xz[0] - start_xz[0];
    diff[1] = end_xz[1] - start_xz[1];
    contact_percent = contact_info->ratio;
    if (contact_percent > 0.75f) {
        nice_point[0] = start_xz[0] + diff[0] * 0.75f;
        nice_point[1] = start_xz[1] + diff[1] * 0.75f;
        return TRUE;
    }
    if (contact_percent < 0.25f) {
        nice_point[0] = start_xz[0] + diff[0] * 0.25f;
        nice_point[1] = start_xz[1] + diff[1] * 0.25f;
        return TRUE;
    }
    return FALSE;
}

#define aMR_SetNicePos func_8093D6E0_jp

void aMR_SetNicePos(xyz_t* nicePos, xyz_t playerPos, f32* start, f32* end,
                    RoomContactInfo* contact, s32 type) {
    f32 nicePoint[2];
    f32* normal;

    normal = contact->normal;
    *nicePos = playerPos;

    switch (type) {
        case 1:
        case 2:
            if (start[0] == end[0]) {
                f32 lengthZ = (start[1] - end[1] >= 0.0f) ? start[1] - end[1] : -(start[1] - end[1]);
                if (lengthZ > 40.0f) {
                    if (func_8093D604_jp(nicePoint, playerPos, start, end, contact)) {
                        nicePos->z = nicePoint[1];
                    }
                } else {
                    nicePos->z = (start[1] + end[1]) * 0.5f;
                }
            } else if (start[1] == end[1]) {
                f32 lengthX = (start[0] - end[0] >= 0.0f) ? start[0] - end[0] : -(start[0] - end[0]);
                if (lengthX > 40.0f) {
                    if (func_8093D604_jp(nicePoint, playerPos, start, end, contact)) {
                        nicePos->x = nicePoint[0];
                    }
                } else {
                    nicePos->x = (start[0] + end[0]) * 0.5f;
                }
            }
            break;
        case 0:
            if (start[0] == end[0]) {
                nicePos->z = (start[1] + end[1]) * 0.5f;
                if (normal[0] > 0.0f) {
                    nicePos->x = start[0] + 20.0f;
                } else {
                    nicePos->x = start[0] - 20.0f;
                }
            } else if (start[1] == end[1]) {
                nicePos->x = (start[0] + end[0]) * 0.5f;
                if (normal[1] > 0.0f) {
                    nicePos->z = start[1] + 20.0f;
                } else {
                    nicePos->z = start[1] - 20.0f;
                }
            }
            break;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093D9C0_jp.s")

void aMR_RequestForceOpenDemo(My_Room* room) {
    room->state = 8;
    room->forceOpenDemoFlag = TRUE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093DB64_jp.s")

s32 func_8093E178_jp(s32 direction) {
    extern s32 D_8094CF2C_jp[];
    return D_8094CF2C_jp[direction];
}

s32 func_8093E190_jp(RoomContactInfo* contact) {
    extern s32 func_8093C5C0_jp(RoomFurnitureEntry*);
    if (contact->contact == TRUE && contact->furnitureId >= 0 && contact->furnitureId < D_80947568_jp) {
        return func_8093C5C0_jp(&D_80947560_jp[contact->furnitureId]);
    }
    return FALSE;
}

f32 aMR_PointDist2(const xyz_t* p0, const xyz_t* p1) {
    f32 x = p0->x - p1->x;
    f32 z = p0->z - p1->z;
    return x*x + z*z;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093E234_jp.s")

s32 aMR_GokiburiPos_Rotate(xyz_t* pos, RoomFurnitureEntry* entry, Actor* player) {
    extern s32 func_8093E234_jp(xyz_t*, RoomFurnitureEntry*, Actor*, s32);
    if (entry->originalShapeType == aFTR_SHAPE_TYPEA || entry->originalShapeType == aFTR_SHAPE_TYPEC) {
        return FALSE;
    }
    return func_8093E234_jp(pos, entry, player, TRUE);
}

s32 aMR_GokiburiPos_Pull(xyz_t* pos, RoomFurnitureEntry* entry, Actor* player) {
    extern s32 func_8093E234_jp(xyz_t*, RoomFurnitureEntry*, Actor*, s32);
    return func_8093E234_jp(pos, entry, player, TRUE);
}

s32 aMR_GokiburiPos_Push(xyz_t* pos, RoomFurnitureEntry* entry, Actor* player) {
    extern s32 func_8093E234_jp(xyz_t*, RoomFurnitureEntry*, Actor*, s32);
    return func_8093E234_jp(pos, entry, player, FALSE);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093E648_jp.s")

void aMR_SetBubu(Actor* player, My_Room* room, Game* game, s16* bubu) {
    if (common_data.clip.unk_090 != NULL) {
        common_data.clip.unk_090->unk_00(0x2E, player->world.pos, 2, 0, game, 0xFFFF, 0, 0);
    }
    room->pullTimer = 0;
    room->pushTimer = 0;
    if (bubu != NULL) {
        *bubu = TRUE;
    }
}

s32 aMR_ConvertDirectLevel(s32 direction) {
    extern s16 D_8094CF58_jp[];
    if (direction >= 0 && direction < 4) {
        return D_8094CF58_jp[direction];
    }
    return -1;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093EA60_jp.s")

void aMR_SetRotateSE(RoomFurnitureEntry* entry) {
    if ((mFI_GetFieldId() & 0xF000) == 0x6000) {
        sAdo_OngenTrgStart(0x41A, &entry->position);
    }
}

void aMR_GetPullSlip(xyz_t* pos, xyz_t target, s32 x, s32 z, s32 direction) {
    *pos = target;
    switch (direction) {
        case aMR_DIRECT_UP:
        case aMR_DIRECT_DOWN:
            pos->x = (f32)x * 40.0f + 20.0f;
            break;
        default:
            pos->z = (f32)z * 40.0f + 20.0f;
            break;
    }
}

s32 aMR_CheckSlidePullJudgeType(RoomContactInfo* contact, FurnitureActorProfile* profile) {
    if ((u8)profile->unk38 == aFTR_SHAPE_TYPEC) {
        return TRUE;
    }
    if ((u8)profile->unk38 < aFTR_SHAPE_TYPEA) {
        if (contact->contactDirection == 2 || contact->contactDirection == 0) {
            return TRUE;
        }
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093EBF4_jp.s")

extern s32 func_80945ED8_jp(
    u16*, s32*, s32, s32, s16);

s32 func_8093EE40_jp(
    xyz_t* pos,
    xyz_t* target,
    Actor* actor,
    xyz_t offset,
    s32 direction) {
    u16* fg = aMR_GetLayerTopFg(0);
    if (fg != NULL) {
        s32 utX;
        s32 utZ;
        utX = (s32)(actor->world.pos.x / 40.0f);
        utZ = (s32)(actor->world.pos.z / 40.0f);

        if (aMR_Direct2PlussUnit(&utX, &utZ, direction)) {
            if (fg[utZ * 16 + utX] == 0xFFFE) {
                return TRUE;
            }

            {
                u16 item;
                s32 id;
                func_80945ED8_jp(&item, &id, utX, utZ, 0);

                if (((item >= 0x1000 && item < 0x1ECD) ||
                     item == 0x1F27) &&
                    id >= 0 && id < D_80947568_jp) {
                    RoomFurnitureEntry* entry = &D_80947560_jp[id];
                    FurnitureActorProfile* profile = B_8094E1F0_jp[entry->name];

                    if (profile != NULL &&
                        (((u16)profile->unk3E >> 4) & 1) == FALSE) {
                        return TRUE;
                    }
                }
            }
        }

        pos->x = actor->world.pos.x + offset.x;
        pos->y = actor->world.pos.y + offset.y;
        pos->z = actor->world.pos.z + offset.z;

        target->x = pos->x;
        target->y = pos->y;
        target->z = pos->z;

        return FALSE;
    }

    return TRUE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093F010_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093F438_jp.s")

s32 aMR_DecideKurukuruDirect(My_Room* room, s16* state, RoomContactInfo* contact, RoomFurnitureEntry* entry, Game* game) {
    typedef struct RotateDirection {
        s32 left;
        s32 right;
    } RotateDirection;
    extern RotateDirection D_8094C660_jp[];
    s32 direct = contact->direction;
    s32 left = D_8094C660_jp[direct].left;
    s32 right = D_8094C660_jp[direct].right;
    if (room->allowRotationFlag) {
        if (aMR_JudgeStickFull(left, game)) {
            *state = aFTR_STATE_WAIT_LROTATE;
            entry->stateTimer = 3;
            return TRUE;
        }
        if (aMR_JudgeStickFull(right, game)) {
            *state = aFTR_STATE_WAIT_RROTATE;
            entry->stateTimer = 3;
            return TRUE;
        }
    }
    return FALSE;
}

void aMR_SetTargetAngle(RoomFurnitureEntry* entry) {
    if (entry->state == aFTR_STATE_WAIT_RROTATE) {
        entry->targetAngleY = entry->angleY - 90.0f;
    } else {
        entry->targetAngleY = entry->angleY + 90.0f;
    }
}

s_xyz* aMR_GetRotateForbidData(s16 state, u8 shape) {
    extern RoomRotateForbid D_8094C880_jp[];
    s_xyz* result;
    if (state == aFTR_STATE_WAIT_RROTATE) {
        result = D_8094C880_jp[shape].right;
    } else {
        result = D_8094C880_jp[shape].left;
    }
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093F8F4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093F9D4_jp.s")

s32 aMR_RotatePermission(RoomFurnitureEntry* entry,
                     Actor* player, s16 state) {
    s32 playerX;
    s32 playerZ;
    s32 playerUnit;
    s32 furnitureX;
    s32 furnitureZ;
    s32 furnitureUnit;

    aMR_Wpos2PlaceNumber(&playerX, &playerZ,
                         player->world.pos, 0);
    playerUnit = playerZ * 16 + playerX;

    aMR_Wpos2PlaceNumber(&furnitureX, &furnitureZ,
                         entry->position,
                         entry->shapeType);
    furnitureUnit = furnitureZ * 16 + furnitureX;

    if (func_8093F8F4_jp(entry, state,
                          playerUnit, furnitureUnit)) {
        if (func_8093F9D4_jp(entry, state,
                             furnitureUnit)) {
            return TRUE;
        } else {
            return FALSE;
        }
    } else {
        return FALSE;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093FBE0_jp.s")

void aMR_TypeChangeByRotate(RoomFurnitureEntry* entry) {
    extern u8 D_8094CFF4_jp[], D_8094CFF0_jp[];
    if (entry->state == aFTR_STATE_WAIT_LROTATE) {
        entry->shapeType = D_8094CFF4_jp[entry->shapeType];
    } else {
        entry->shapeType = D_8094CFF0_jp[entry->shapeType];
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093FD14_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8093FF64_jp.s")

s32 aMR_GetBedHeadDirect(RoomFurnitureEntry* entry) {
    u16 angle = entry->shortAngleY;
    if (angle >= 0x3FFE && angle <= 0x4002) {
        return aMR_DIRECT_DOWN;
    } else if (angle >= 0x7FFE && angle <= 0x8002) {
        return aMR_DIRECT_RIGHT;
    } else if (angle >= 0xBFFE && angle <= 0xC002) {
        return aMR_DIRECT_UP;
    } else {
        return aMR_DIRECT_LEFT;
    }
}

/* GameCube aMR_Wpos2FtrInfo; native profile fields are loaded unsigned; original N64 behavior. */
s32 func_80945ED8_jp(u16*, s32*, s32, s32, s16);

RoomFurnitureEntry* func_80940378_jp(
    xyz_t pos, u8* action, u16* interaction, s16 layer) {
    s32 utX;
    s32 utZ;
    u16 item;
    s32 id;
    RoomFurnitureEntry* entry;
    FurnitureActorProfile* profile;

    *action = 0;
    *interaction = 0;

    if (mFI_Wpos2UtNum(&utX, &utZ, pos)) {
        func_80945ED8_jp(&item, &id, utX, utZ, layer);

        if (((item >= 0x1000 && item < 0x1ECD) ||
             item == 0x1F27) &&
            id >= 0 && id < D_80947568_jp) {
            entry = &D_80947560_jp[id];
            profile = B_8094E1F0_jp[entry->name];

            if (profile != NULL) {
                *action = *(u8*)&profile->unk3C;
                *interaction = *(u16*)&profile->unk3E;
                return entry;
            }
        }
    }

    return NULL;
}

/* GameCube aMR_GetUnderfootSidePos; use native bed flags and positions. */
s32 func_80940498_jp(xyz_t* left, xyz_t* right, RoomFurnitureEntry* entry, u8 exist) {
    extern xyz_t D_8094D03C_jp;
    u16 name = entry->name;
    FurnitureActorProfile* profile = B_8094E1F0_jp[name];

    *left = D_8094D03C_jp;
    *right = D_8094D03C_jp;

    if (profile != NULL && exist) {
        if ((*(u8*)&profile->unk3C >> 3) & 1) {
            xyz_t pos = entry->basePosition;
            f32 angle = (s16)entry->shortAngleY * 0.00009587380191f;

            left->x = pos.x + 40.0f;
            left->y = pos.y;
            left->z = pos.z - 40.0f;
            sMath_RotateY(left, angle);
            left->x += entry->position.x;
            left->y += entry->position.y;
            left->z += entry->position.z;

            right->x = pos.x + 40.0f;
            right->y = pos.y;
            right->z = pos.z + 40.0f;
            sMath_RotateY(right, angle);
            right->x += entry->position.x;
            right->y += entry->position.y;
            right->z += entry->position.z;

            return TRUE;
        }

        if ((*(u8*)&profile->unk3C >> 4) & 1) {
            xyz_t pos = entry->basePosition;
            f32 angle = (s16)entry->shortAngleY * 0.00009587380191f;

            left->x = pos.x + 20.0f;
            left->y = pos.y;
            left->z = pos.z - 60.0f;
            sMath_RotateY(left, angle);
            left->x += entry->position.x;
            left->y += entry->position.y;
            left->z += entry->position.z;

            right->x = pos.x + 20.0f;
            right->y = pos.y;
            right->z = pos.z + 60.0f;
            sMath_RotateY(right, angle);
            right->x += entry->position.x;
            right->y += entry->position.y;
            right->z += entry->position.z;

            return TRUE;
        }

    }
    return FALSE;
}

/* GameCube aMR_GetPillowSidePos; use native bed flags and positions. */
s32 func_80940784_jp(xyz_t* left, xyz_t* right, RoomFurnitureEntry* entry, u8 exist) {
    extern xyz_t D_8094D048_jp;
    u16 name = entry->name;
    FurnitureActorProfile* profile = B_8094E1F0_jp[name];

    *left = D_8094D048_jp;
    *right = D_8094D048_jp;

    if (profile != NULL && exist) {
        if ((*(u8*)&profile->unk3C >> 3) & 1) {
            xyz_t pos = entry->basePosition;
            f32 angle = (s16)entry->shortAngleY * 0.00009587380191f;

            left->x = pos.x;
            left->y = pos.y;
            left->z = pos.z - 40.0f;
            sMath_RotateY(left, angle);
            left->x += entry->position.x;
            left->y += entry->position.y;
            left->z += entry->position.z;

            right->x = pos.x;
            right->y = pos.y;
            right->z = pos.z + 40.0f;
            sMath_RotateY(right, angle);
            right->x += entry->position.x;
            right->y += entry->position.y;
            right->z += entry->position.z;

            return TRUE;
        }

        if ((*(u8*)&profile->unk3C >> 4) & 1) {
            xyz_t pos = entry->basePosition;
            f32 angle = (s16)entry->shortAngleY * 0.00009587380191f;

            left->x = pos.x - 20.0f;
            left->y = pos.y;
            left->z = pos.z - 60.0f;
            sMath_RotateY(left, angle);
            left->x += entry->position.x;
            left->y += entry->position.y;
            left->z += entry->position.z;

            right->x = pos.x - 20.0f;
            right->y = pos.y;
            right->z = pos.z + 60.0f;
            sMath_RotateY(right, angle);
            right->x += entry->position.x;
            right->y += entry->position.y;
            right->z += entry->position.z;

            return TRUE;
        }

    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80940A64_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80940D4C_jp.s")

s32 func_809410FC_jp(RoomFurnitureEntry* entry,
                     Actor* player,
                     RoomContactInfo* contact) {
    s32 direction = contact->direction;
    s32 x0;
    s32 z0;
    s32 x1;
    s32 z1;
    u16* fg;
    u16 first;
    u16 second;

    if (aMR_GetTypeBPlaceInfo(&x0, &z0, &x1, &z1,
                              entry->shapeType,
                              entry->position)) {
        fg = aMR_GetLayerTopFg(0);

        if (fg != NULL &&
            aMR_Direct2PlussUnit(&x0, &z0, direction) &&
            aMR_Direct2PlussUnit(&x1, &z1, direction)) {
            first = fg[z0 * 16 + x0];
            second = fg[z1 * 16 + x1];

            if (!((first >= 0x1000 &&
                   first < 0x1ECD) || first == 0x1F27) &&
                !((second >= 0x1000 &&
                   second < 0x1ECD) || second == 0x1F27)) {
                return TRUE;
            }
        }
    }

    return FALSE;
}

/* GameCube aMR_SetOpenFtrDemoData */
void aMR_SetOpenFtrDemoData(My_Room* room, RoomFurnitureEntry* entry, RoomContactInfo* contact) {
    entry->interaction = 1;
    room->msgTimer = 0;
    room->interactionState = 1;
    room->furnitureInteraction = TRUE;
    room->selectedFurniture = contact->furnitureId;
    room->pullTimer = 0;
}

/* GameCube aMR_SetMDFtrDemoData; original native behavior retained. */
void func_80941258_jp(My_Room* room, RoomFurnitureEntry* entry, RoomContactInfo* contact) {
    entry->interaction = TRUE;
    room->msgTimer = 0;
    room->interactionState = 16;
    room->furnitureInteraction = TRUE;
    room->selectedFurniture = contact->furnitureId;
    room->pullTimer = 0;
}

extern s32 func_800B3A74_jp(void);

#define aMR_JudgeDemoStart func_80941284_jp

s32 aMR_JudgeDemoStart(My_Room* room, RoomContactInfo* contact, Game* game, Actor* player) {
    s32 stick;
    u16 name;
    RoomFurnitureEntry* entry;
    FurnitureActorProfile* profile;

    if (room->forceOpenDemoFlag == TRUE &&
        room->state == 8 && room->furnitureInteraction == FALSE &&
        contact->contact == TRUE && contact->region == 2 &&
        func_800B3A74_jp() == FALSE) {
        stick = aMR_Get3dDirectStatus(contact->direction);
        if (stick == 0) {
            entry = &D_80947560_jp[contact->furnitureId];
            name = entry->name;
            profile = B_8094E1F0_jp[name];

            if (profile != NULL) {
                if (contact->contactDirection == 2 &&
                    ((((s32)(u16)profile->unk3E >> 1) & 1) || (((s32)(u16)profile->unk3E >> 2) & 1))) {
                    if (entry->interaction == FALSE) {
                        aMR_SetOpenFtrDemoData(room, entry, contact);
                        room->forceOpenDemoFlag = FALSE;
                        return TRUE;
                    }
                } else if (contact->contactDirection == 2 &&
                           ((u16)profile->unk3E & 1)) {
                    if (entry->interaction == FALSE) {
                        if (profile->unk38 == 4) {
                            aMR_SetOpenFtrDemoData(room, entry, contact);
                            room->forceOpenDemoFlag = FALSE;
                            return TRUE;
                        }

                        if (func_809410FC_jp(entry, player, contact)) {
                            aMR_SetOpenFtrDemoData(room, entry, contact);
                            room->forceOpenDemoFlag = FALSE;
                            return TRUE;
                        } else {
                            aMR_SetBubu(player, room, game, &room->pullBubu);
                            room->forceOpenDemoFlag = FALSE;
                            return FALSE;
                        }
                    }
                } else {
                    room->state = 6;
                    room->pullTimer = 0;
                }
            }
        }
    }

    if (room->furnitureInteraction == TRUE) {
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8094146C_jp.s")

void func_80941818_jp(xyz_t* pos, s32 direction) {
    xyz_t* offset = &D_FLT_8094D068_jp[direction];
    pos->x += offset->x;
    pos->y += offset->y;
    pos->z += offset->z;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80941868_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80941C08_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80941DC8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80941FA0_jp.s")

f32 func_80942174_jp(const xyz_t* p0, const xyz_t* p1) {
    f32 x = p0->x - p1->x;
    f32 z = p0->z - p1->z;
    return sqrtf(x*x + z*z);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809421A8_jp.s")

void aMR_MakeBaseFurnitureCollisionData(RoomFurnitureEdge* edge,
                      u16 name, xyz_t scale) {
    FurnitureActorProfile* profile =
        B_8094E1F0_jp[name];
    u8 shape = profile->unk38;
    RoomFurnitureSize* size = D_80947620_jp[shape];

    f32 up;
    f32 right;
    f32 left;
    f32 down;
    f32 edgeX;
    f32 edgeZ;
    f32 height;

    up = size->z[1];
    right = size->x[1];
    left = size->x[0];
    down = size->z[0];
    edgeX = size->edge[0];
    edgeZ = size->edge[1];
    height = profile->height;

    edge[0].start[0] = -(right * scale.x);
    edge[0].start[1] = -(left * scale.z);
    edge[0].end[0] = up * scale.x;
    edge[0].end[1] = -(left * scale.z);
    edge[0].height = height * scale.y;
    edge[0].edgeContactRatio = edgeX;

    edge[1].end[0] = -(right * scale.x);
    edge[1].end[1] = -(left * scale.z);
    edge[1].start[0] = -(right * scale.x);
    edge[1].start[1] = down * scale.z;
    edge[1].height = height * scale.y;
    edge[1].edgeContactRatio = edgeZ;

    edge[2].end[0] = -(right * scale.x);
    edge[2].end[1] = down * scale.z;
    edge[2].start[0] = up * scale.x;
    edge[2].start[1] = down * scale.z;
    edge[2].height = height * scale.y;
    edge[2].edgeContactRatio = edgeX;

    edge[3].start[0] = up * scale.x;
    edge[3].start[1] = -(left * scale.z);
    edge[3].end[0] = up * scale.x;
    edge[3].end[1] = down * scale.z;
    edge[3].height = height * scale.y;
    edge[3].edgeContactRatio = edgeZ;
}

void aMR_PlussPosition(RoomFurnitureEdge* edge,
                      xyz_t* offset) {
    s32 i;

    for (i = 0; i < 4; i++) {
        edge[i].start[0] += offset->x;
        edge[i].start[1] += offset->z;
        edge[i].end[0] += offset->x;
        edge[i].end[1] += offset->z;
    }
}

void aMR_RotateFurnitureCollisionData(RoomFurnitureEdge* edge, f32 amount) {
    s32 i;
    for (i = 0; i < 4; i++) {
        func_8093C540_jp(edge[i].start, amount);
        func_8093C540_jp(edge[i].end, amount);
        func_8093C540_jp(edge[i].normal, amount);
    }
}

void aMR_MakeFurnitureCollisionData(RoomFurnitureEdge* edge,
                      RoomFurnitureEntry* entry) {
    u16 name;
    xyz_t scale;
    xyz_t position;
    xyz_t basePosition;
    f32 angle;

    name = entry->name;
    scale = entry->scale;
    position = entry->position;
    basePosition = entry->basePosition;
    angle = entry->angleY * 0.01745329238f;

    func_809421A8_jp(edge);

    scale.x = 1.0f;
    scale.y = 1.0f;
    scale.z = 1.0f;

    func_809421FC_jp(edge, name, scale);
    func_80942318_jp(edge, &basePosition);
    aMR_RotateFurnitureCollisionData(edge, angle);
    func_80942318_jp(edge, &position);
}

/* Rebuild collision edges for occupied furniture and cache planar player distance. */
void func_809425D8_jp(Game_Play* play) {
    extern struct Player* get_player_actor_withoutCheck(Game_Play*);
    extern void func_809424D8_jp(RoomFurnitureEdge*, RoomFurnitureEntry*);
    RoomFurnitureEntry* entry = D_80947560_jp;
    u8* used = D_80947564_jp;
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);
    s32 i;

    for (i = 0; i < D_80947568_jp; i++, entry++, used++) {
        if (*used) {
            func_809424D8_jp(entry->edgeCollision, entry);
            entry->distance = func_80942174_jp(&player->world.pos, &entry->position);
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80942688_jp.s")

extern u8 D_8094D0A4_jp[];

s32 func_809426C4_jp(s32 from, s32 to,
                     u16 furniture, u16 direction) {
    FurnitureActorProfile* profile =
        B_8094E1F0_jp[furniture];

    if (profile != NULL) {
        u8 shape = profile->unk38;

        if (shape == 3) {
            shape = D_8094D0A4_jp[direction];
        }

        if (aMR_JudgeFurnitureMove(shape, to)) {
            if (((u16)profile->unk3E >> 4) & 1) {
                return TRUE;
            }

            switch (shape) {
                case 4:
                    if (to != from) {
                        return TRUE;
                    }
                    break;

                case 0:
                    if (to != from) {
                        s32 next = from + 16;
                        if (to != next) return TRUE;
                    }
                    break;

                case 1:
                    if (to != from) {
                        s32 next = from + 1;
                        if (to != next) return TRUE;
                    }
                    break;

                case 2:
                    if (to != from && to + 16 != from) {
                        return TRUE;
                    }
                    break;

                case 3:
                    if (to != from && to + 1 != from) {
                        return TRUE;
                    }
                    break;

                case 5:
                    if (to != from && to + 1 != from &&
                        to + 16 != from && to + 17 != from) {
                        return TRUE;
                    }
                    break;
            }
        }
    }

    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80942824_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80942914_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809430A0_jp.s")

s32 func_80943234_jp(u16 id) {
    if (func_8093678C_jp(id)) {
        if (aMR_CheckFurnitureBankExist(id)) {
            return TRUE;
        }
        if (aMR_SearchFurnitureBankVacancy()) {
            return TRUE;
        }
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80943294_jp.s")

void func_80943AF8_jp(void) {
    RoomFurnitureEntry* entry = D_80947560_jp;
    u8* used = D_80947564_jp;
    s32 i;
    for (i = 0; i < D_80947568_jp; i++) {
        if (*used) {
            entry->unk_0CC = 0;
        }
        used++;
        entry++;
    }
}

u16 aMR_GetSaveAngle(f32 angle, u16 item) {
    f32 radians = 0.01745329238f * angle;
    f32 sin = sinf_table(radians);
    f32 cos = cosf_table(radians);

    if (sin > 0.8f) {
        item |= 1;
    } else if (sin < -0.8f) {
        item |= 3;
    }

    if (cos > 0.8f) {
        item |= 0;
    } else if (cos < -0.8f) {
        item |= 2;
    }

    return item;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80943C10_jp.s")

void aMR_CheckControllerNeutral(My_Room* room) {
    f32 x = gamePT->controller.moveX >= 0.0f ? gamePT->controller.moveX : -gamePT->controller.moveX;
    f32 z = gamePT->controller.moveY >= 0.0f ? gamePT->controller.moveY : -gamePT->controller.moveY;

    if (room->allowRotationFlag == FALSE &&
        x <= 0.086f && z <= 0.086f) {
        room->allowRotationFlag = TRUE;
    }
}

void aMR_FtrPull(RoomFurnitureEntry* entry,
                      Game_Play* play, My_Room* room) {
    SkeletonInfoR* keyframe = &room->keyframe;
    xyz_t* position;
    xyz_t scale = D_8094D0D0_jp;
    f32 speed = keyframe->frameControl.speed;
    s32 state;

    SegmentBaseAddress[6] =
        (uintptr_t)room->animationBuffer - 0x80000000U;

    state = cKF_SkeletonInfo_R_play(
        Lib_SegmentedToVirtual(keyframe));

    position = &entry->position;
    cKF_SkeletonInfo_R_AnimationMove_base(
        position, NULL, &scale,
        room->moveAngle, keyframe);

    if (state == 1) {
        if (speed == 0.0f) {
            room->state = 6;
            entry->state = 0;
            *position = entry->targetPosition;
            keyframe->frameControl.speed = 1.0f;

            cKF_SkeletonInfo_R_AnimationMove_dt(keyframe);
        } else {
            keyframe->frameControl.speed = 0.0f;
        }
    }
}

void aMR_FtrPush(RoomFurnitureEntry* entry,
                      Game_Play* play, My_Room* room) {
    SkeletonInfoR* keyframe = &room->keyframe;
    xyz_t* position;
    xyz_t scale = D_8094D0DC_jp;
    f32 speed = keyframe->frameControl.speed;
    s32 state;

    SegmentBaseAddress[6] =
        (uintptr_t)room->animationBuffer - 0x80000000U;

    state = cKF_SkeletonInfo_R_play(
        Lib_SegmentedToVirtual(keyframe));

    position = &entry->position;
    cKF_SkeletonInfo_R_AnimationMove_base(
        position, NULL, &scale,
        room->moveAngle, keyframe);

    if (state == 1) {
        if (speed == 0.0f) {
            room->state = 6;
            *position = entry->targetPosition;
            entry->state = 0;
            keyframe->frameControl.speed = 1.0f;

            cKF_SkeletonInfo_R_AnimationMove_dt(keyframe);
        } else {
            keyframe->frameControl.speed = 0.0f;
        }
    }

    aMR_CheckFtrAndGoki(&room->actor, entry, play);
}

void func_809442CC_jp(RoomFurnitureEntry* entry, My_Room* room, Game_Play* play) {
}

void func_809442E0_jp(RoomFurnitureEntry* entry, My_Room* room, Game_Play* play) {
    entry->state = 11;
}

void func_809442F8_jp(RoomFurnitureEntry* entry, My_Room* room, Game_Play* play) {
    entry->state = 14;
}

void func_80944310_jp(RoomFurnitureEntry* entry, My_Room* room, Game_Play* play) {
    entry->state = 1;
}

void func_80944328_jp(RoomFurnitureEntry* entry, My_Room* room, Game_Play* play) {
    entry->state = 12;
}

void func_80944340_jp(RoomFurnitureEntry* entry, My_Room* room, Game_Play* play) {
    entry->state = 2;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80944358_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809443FC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809444E8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809445C8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80944A5C_jp.s")

/* Native individual furniture destruction, including bank and switch cleanup. */
void func_80944CA0_jp(RoomFurnitureEntry* entry,
                      Game_Play* play UNUSED,
                      My_Room* room) {
    s32 slot = entry->slot;
    FurnitureActor* furniture = (FurnitureActor*)entry;

    if (D_80947560_jp != NULL && D_80947564_jp != NULL) {
        u16 name = entry->name;
        FurnitureActorProfile* profile =
            B_8094E1F0_jp[name];

        if (D_80947564_jp[slot] != FALSE) {
            if (profile != NULL) {
                aMR_KeepItem2Fg(entry);
                aMR_MiniDiskCommonDt(entry, room);

                if (profile->furnitureActorFunctions != NULL &&
                    profile->furnitureActorFunctions
                           ->furnitureDestroy != NULL) {
                    profile->furnitureActorFunctions
                           ->furnitureDestroy(
                        furniture,
                        aMR_FtrNo2BankAddress(name));
                }
            }

            D_80947564_jp[slot] = FALSE;
            aMR_DeleteFurnitureBank(name);
            aMR_ClearBitSwitch(entry);
        }
    }
}

void func_80944D9C_jp(RoomFurnitureEntry* entry, My_Room* room, Game_Play* play) {
    if (entry->stateTimer <= 0) {
        entry->state = 4;
    }
    entry->stateTimer--;
}

void func_80944DCC_jp(RoomFurnitureEntry* entry, My_Room* room, Game_Play* play) {
    if (entry->stateTimer <= 0) {
        entry->state = 3;
    }
    entry->stateTimer--;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80944DFC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80945028_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80945084_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809452BC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80945330_jp.s")

void func_809454F0_jp(RoomFurnitureEntry* entry, My_Room* room, Game_Play* play) {
    func_80944DFC_jp(room, play);
    func_809452BC_jp(room, play);
    func_80943FF4_jp(room);
}

void func_80945534_jp(RoomFurnitureEntry* entry, My_Room* room, Game_Play* play) {
    func_80944DFC_jp(room, play);
    func_809452BC_jp(room, play);
    func_80943FF4_jp(room);
}

void func_80945578_jp(My_Room* room, Game_Play* play) {
    u32 frame = play->unk_1EA0;

    room->frame15 = 0;
    room->frameMod60 = frame % 60;
    room->frame45 = 0;
    room->frame0 = 0;

    switch (room->frameMod60) {
        case 0:
            room->frame0 = 1;
            break;

        case 15:
            room->frame15 = 1;
            break;

        case 45:
            room->frame45 = 1;
            break;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/My_Room_Actor_move.s")

void func_809457DC_jp(xyz_t* dest, xyz_t pos) {
    if (dest != NULL) {
        *dest = pos;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80945810_jp.s")

void aMR_PlayerMoveFurniture(s32 id, xyz_t pos) {
    if (D_80947560_jp != NULL && D_80947564_jp != NULL) {
        RoomFurnitureEntry* entry = &D_80947560_jp[id];
        entry->position.x = pos.x;
        entry->position.z = pos.z;
    }
}

s32 aMR_ftrID2Wpos(xyz_t* position, s32 id) {
    if (id >= 0 && id < D_80947568_jp &&
        D_80947560_jp != NULL &&
        D_80947564_jp != NULL) {
        RoomFurnitureEntry* entry =
            &D_80947560_jp[id];
        u8* used = &D_80947564_jp[id];

        if (*used) {
            xyz_t pos = entry->position;

            *position = pos;
            return TRUE;
        }
    }

    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80945ED8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8094601C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80946160_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_8094630C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809465CC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809467F0_jp.s")

/* GameCube aMR_LoadPallet; original N64 behavior. */
void func_80946858_jp(FurnitureActorProfile* profile, Game_Play* play) {
    if (profile->unk24 != NULL) {
        if (profile->unk10 != NULL ||
            profile->unk14 != NULL ||
            profile->unk28 != NULL) {
            OPEN_DISPS(play->state.gfxCtx);

            gDPPipeSync(POLY_OPA_DISP++);
            gDPLoadTLUT_pal16(POLY_OPA_DISP++, 15, profile->unk24);

            CLOSE_DISPS(play->state.gfxCtx);
        }

        if (profile->unk18 != NULL ||
            profile->unk1C != NULL ||
            profile->unk28 != NULL) {
            OPEN_DISPS(play->state.gfxCtx);

            gDPPipeSync(POLY_XLU_DISP++);
            gDPLoadTLUT_pal16(POLY_XLU_DISP++, 15, profile->unk24);

            CLOSE_DISPS(play->state.gfxCtx);
        }
    }
}

/* GameCube aMR_LoadTexture; original N64 behavior. */
void func_80946A2C_jp(FurnitureActorProfile* profile, Game_Play* play) {
    if (profile->unk20 != NULL) {
        if (profile->unk10 != NULL ||
            profile->unk14 != NULL ||
            profile->unk28 != NULL) {
            OPEN_DISPS(play->state.gfxCtx);

            gDPPipeSync(POLY_OPA_DISP++);
            gDPLoadTextureBlockS(
                POLY_OPA_DISP++, profile->unk20,
                G_IM_FMT_I, G_IM_SIZ_8b, 64, 64, 0,
                G_TX_MIRROR | G_TX_WRAP,
                G_TX_MIRROR | G_TX_WRAP,
                7, 7, G_TX_NOLOD, G_TX_NOLOD);

            CLOSE_DISPS(play->state.gfxCtx);
        }

        if (profile->unk18 != NULL ||
            profile->unk1C != NULL ||
            profile->unk28 != NULL) {
            OPEN_DISPS(play->state.gfxCtx);

            gDPPipeSync(POLY_XLU_DISP++);
            gDPLoadTextureBlockS(
                POLY_XLU_DISP++, profile->unk20,
                G_IM_FMT_I, G_IM_SIZ_8b, 64, 64, 0,
                G_TX_MIRROR | G_TX_WRAP,
                G_TX_MIRROR | G_TX_WRAP,
                7, 7, G_TX_NOLOD, G_TX_NOLOD);

            CLOSE_DISPS(play->state.gfxCtx);
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80946C58_jp.s")

void aMR_DrawRegistModel(FurnitureActorProfile* profile,
                      Game_Play* play) {
    OPEN_DISPS(play->state.gfxCtx);

    if (profile->unk10 != NULL ||
        profile->unk14 != NULL) {
        gSPMatrix(POLY_OPA_DISP++,
                  _Matrix_to_Mtx_new(play->state.gfxCtx),
                  G_MTX_MODELVIEW | G_MTX_LOAD |
                  G_MTX_NOPUSH);
    }

    if (profile->unk10 != NULL) {
        gSPDisplayList(POLY_OPA_DISP++, profile->unk10);
    }
    if (profile->unk14 != NULL) {
        gSPDisplayList(POLY_OPA_DISP++, profile->unk14);
    }

    if (profile->unk18 != NULL ||
        profile->unk1C != NULL) {
        gSPMatrix(POLY_XLU_DISP++,
                  _Matrix_to_Mtx_new(play->state.gfxCtx),
                  G_MTX_MODELVIEW | G_MTX_LOAD |
                  G_MTX_NOPUSH);
    }

    if (profile->unk18 != NULL) {
        gSPDisplayList(POLY_XLU_DISP++, profile->unk18);
    }
    if (profile->unk1C != NULL) {
        gSPDisplayList(POLY_XLU_DISP++, profile->unk1C);
    }

    CLOSE_DISPS(play->state.gfxCtx);
}

/* GameCube aMR_DrawSkelShape; original N64 behavior. */
void func_80946E68_jp(FurnitureActor* furniture, FurnitureActorProfile* profile, Game_Play* play) {
    if (profile->unk28 != NULL) {
        SkeletonInfoR* keyframe = &furniture->skeletonInfo;
        s32 frame = play->state.frameCounter & 1;
        Mtx* mtx = furniture->matrix[frame];

        OPEN_DISPS(play->state.gfxCtx);
        gSPMatrix(POLY_OPA_DISP++, _Matrix_to_Mtx_new(play->state.gfxCtx), G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPMatrix(POLY_XLU_DISP++, _Matrix_to_Mtx_new(play->state.gfxCtx), G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        CLOSE_DISPS(play->state.gfxCtx);

        cKF_Si3_draw_R_SV(play, keyframe, mtx, NULL, NULL, NULL);
    }
}

void aMR_DrawUniqueShape(RoomFurnitureEntry* entry,
                      My_Room* room,
                      FurnitureActorProfile* profile,
                      Game_Play* play) {
    if (profile->furnitureActorFunctions != NULL &&
        profile->furnitureActorFunctions->furnitureDraw
            != NULL) {
        u8* data = aMR_FtrNo2BankAddress(entry->name);

        OPEN_DISPS(play->state.gfxCtx);

        gSPMatrix(POLY_OPA_DISP++,
                  _Matrix_to_Mtx_new(play->state.gfxCtx),
                  G_MTX_MODELVIEW | G_MTX_LOAD |
                  G_MTX_NOPUSH);

        gSPMatrix(POLY_XLU_DISP++,
                  _Matrix_to_Mtx_new(play->state.gfxCtx),
                  G_MTX_MODELVIEW | G_MTX_LOAD |
                  G_MTX_NOPUSH);

        CLOSE_DISPS(play->state.gfxCtx);

        profile->furnitureActorFunctions->furnitureDraw(
            (FurnitureActor*)entry, &room->actor, play, data);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_80947024_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809472D0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_My_Room/ac_my_room/func_809473D4_jp.s")

void My_Room_Actor_draw(Actor* thisx, Game_Play* game_play) {
    My_Room* room = (My_Room*)thisx;

    SegmentBaseAddress[6] =
        (uintptr_t)room->animationBuffer - 0x80000000U;

    OPEN_DISPS(game_play->state.gfxCtx);

    gSPSegment(POLY_OPA_DISP++, 6,
               room->animationBuffer);
    gSPSegment(POLY_XLU_DISP++, 6,
               room->animationBuffer);

    CLOSE_DISPS(game_play->state.gfxCtx);

    func_809472D0_jp(room, game_play);
    func_809473D4_jp(room, game_play);
}
