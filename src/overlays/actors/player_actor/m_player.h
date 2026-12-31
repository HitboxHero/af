#ifndef M_PLAYER_H
#define M_PLAYER_H

#include "ultra64.h"
#include "m_actor.h"
#include "m_collision_obj.h"
#include "m_controller.h"
#include "unk.h"
#include "c_keyframe.h"

struct Game;
struct Game_Play;
struct Player;

typedef void (*PlayerSetForcePositionAngleProc)(struct Game*, const xyz_t*, const s_xyz*, u8);

typedef enum Player_StatusLevel {
    Player_WAIT,
    Player_WALK,
    Player_RUN,
    Player_DASH
} Player_StatusLevel;

typedef enum Player_MainIndex {
    Player_INDEX_SITDOWN = 0x22,
    Player_INDEX_SWING_AXE = 0x25,
    Player_INDEX_REFLECT_AXE = 0x27,
} Player_MainIndex;

typedef enum Player_ItemKind {
    Player_ITEM_KIND_START,
    Player_ITEM_KIND_AXE = Player_ITEM_KIND_START,
    Player_ITEM_KIND_NET,
    Player_ITEM_KIND_UMBRELLA00,
    Player_ITEM_KIND_UMBRELLA01,
    Player_ITEM_KIND_UMBRELLA02,
    Player_ITEM_KIND_UMBRELLA03,
    Player_ITEM_KIND_UMBRELLA04,
    Player_ITEM_KIND_UMBRELLA05,
    Player_ITEM_KIND_UMBRELLA06,
    Player_ITEM_KIND_UMBRELLA07,
    Player_ITEM_KIND_UMBRELLA08,
    Player_ITEM_KIND_UMBRELLA09,
    Player_ITEM_KIND_UMBRELLA10,
    Player_ITEM_KIND_UMBRELLA11,
    Player_ITEM_KIND_UMBRELLA12,
    Player_ITEM_KIND_UMBRELLA13,
    Player_ITEM_KIND_UMBRELLA14,
    Player_ITEM_KIND_UMBRELLA15,
    Player_ITEM_KIND_UMBRELLA16,
    Player_ITEM_KIND_UMBRELLA17,
    Player_ITEM_KIND_UMBRELLA18,
    Player_ITEM_KIND_UMBRELLA19,
    Player_ITEM_KIND_UMBRELLA20,
    Player_ITEM_KIND_UMBRELLA21,
    Player_ITEM_KIND_UMBRELLA22,
    Player_ITEM_KIND_UMBRELLA23,
    Player_ITEM_KIND_UMBRELLA24,
    Player_ITEM_KIND_UMBRELLA25,
    Player_ITEM_KIND_UMBRELLA26,
    Player_ITEM_KIND_UMBRELLA27,
    Player_ITEM_KIND_UMBRELLA28,
    Player_ITEM_KIND_UMBRELLA29,
    Player_ITEM_KIND_UMBRELLA30,
    Player_ITEM_KIND_UMBRELLA31,
    Player_ITEM_KIND_ROD,
    Player_ITEM_KIND_SCOOP
} Player_ItemKind;

#define Player_ITEM_KIND_CHECK(kind, min, max) (kind >= min && kind < max + 1)
#define Player_ITEM_IS_AXE(kind) (kind == Player_ITEM_KIND_AXE)
#define Player_ITEM_IS_NET(kind) (kind == Player_ITEM_KIND_NET)
#define Player_ITEM_IS_ROD(kind) (kind == Player_ITEM_KIND_ROD)
#define Player_ITEM_IS_SCOOP(kind) (kind == Player_ITEM_KIND_SCOOP)
#define Player_ITEM_IS_UMBRELLA(kind) \
    (Player_ITEM_KIND_CHECK(kind, Player_ITEM_KIND_UMBRELLA00, Player_ITEM_KIND_UMBRELLA31))
#define Player_ITEM_IS_VALID(kind) (Player_ITEM_KIND_CHECK(kind, Player_ITEM_KIND_START, Player_ITEM_KIND_SCOOP))

typedef struct PlayerControllerData {
    /* 0x00 */ Controller controller;
    /* 0x38 */ s8 triggerButtonA;
    /* 0x39 */ s8 buttonA;
    /* 0x3A */ s8 triggerButtonB;
    /* 0x3B */ s8 buttonB;
    /* 0x3C */ u16 equippedItem;
} PlayerControllerData; // size = 0x40;

typedef struct Player_MainWade {
    s32 dir;
    xyz_t startPos;
    xyz_t endPos;
    f32 timer;    
} Player_MainWade;

typedef struct Player_MainSitdown {
    s32 ftrIdx;
} Player_MainSitdown;

typedef struct Player_MainCommonAxe {
    /* 0x00 */ xyz_t target;
    /* 0x0C */ u16 item;
    /* 0x0E */ u16 damage;
} Player_MainCommonAxe;

typedef struct Player_MainSwingAxe {
    /* 0x00 */ Player_MainCommonAxe axeCommon;
    /* 0x10 */ s32 treeUtX;
    /* 0x14 */ s32 treeUtZ;
    /* 0x18 */ s32 beeFlag;
    /* 0x1C */ s16 beeAngle;
    /* 0x20 */ s32 beeCounter;
} Player_MainSwingAxe;

typedef struct Player_MainReflectAxe {
    /* 0x00 */ Player_MainCommonAxe axeCommon;
    /* 0x10 */ Actor* reflectActor;
} Player_MainReflectAxe;


typedef union Player_MainIndexData {
    Player_MainWade wade;
    Player_MainSitdown sitdown;
    Player_MainSwingAxe swingAxe;
    Player_MainReflectAxe reflectAxe;
    xyz_t castRodGoal;
    xyz_t scoopTarget;
    xyz_t shakeTarget;
    f32 putawayRodTimer;
    f32 swingNetTimer;
    s32 putawayNetExchangeFlag;
    f32 stungBeeTimer;
    s32 stopNetState;
    u8 forceAlignment[72];
} Player_MainIndexData;

typedef void* (*PlayerUnk122CFunc)(struct Game_Play*);
typedef void (*PlayerUnk1230Func)(struct Player*, struct Game_Play*, Actor*, s32, xyz_t*, f32);
typedef f32 (*PlayerUnk1234Func)(struct Player*, struct Game_Play*);
typedef void (*PlayerUnk1238Func)(struct Player*, struct Game_Play*, Actor*, s32);
typedef s32 (*SetMgrGetEndPosProc)(struct Game*, xyz_t*);

typedef struct Player {
    /* 0x0000 */ Actor actor;
    /* 0x0174 */ SkeletonInfoR skeletonInfo0;
    /* 0x01E4 */ SkeletonInfoR skeletonInfo1;
    /* 0x0254 */ u8 unk_0254[0x0CE8 - 0x0254];
    /* 0x0CE8 */ s32 unk_0CE8;
    /* 0x0CEC */ s32 unk_0CEC;
    /* 0x0CF0*/  s32 nowMainIndex;
    /* 0x0CF4*/  s32 unk_0CF4;
    /* 0x0CF8 */ s32 changedMainIndex;
    /* 0x0CFC */ s32 unk_0CFC;
    /* 0x0D00 */ s32 requestedMainIndex;
    /* 0x0D04 */ s32 requestedMainIndexPriority;
    /* 0x0D08 */ s32 requestedMainIndexChanged;
    /* 0x0D0C */ s32 settledRequestedMainIndexPriority;
    /* 0x0D10 */ Player_MainIndexData mainIndexData;
    /* 0x0D58 */ u8 unk_0D58[0x0DA4 - 0x0D58];
    /* 0x0DA4 */ s32 unk_0DA4;
    /* 0x0DA8 */ s32 unk_0DA8;
    /* 0x0DAC */ UNK_TYPE unk_0DAC;
    /* 0x0DB0 */ UNK_TYPE unk_0DB0;
    /* 0x0DB4 */ s32 partTableIndex;
    /* 0x0DB8 */ s16 unk_0DB8[2];
    /* 0x0DBC */ u8* unk_0DBC[2];
    /* 0x0DC4 */ UNK_TYPE1 unk_0DC4[0x18];
    /* 0x0DDC */ UNK_TYPE unk_0DDC[2];
    /* 0x0DE4 */ UNK_TYPE unk_0DE4[2];
    /* 0x0DEC */ UNK_TYPE1 unk_0DEC[4];
    /* 0x0DF0 */ f32 unk_0DF0;
    /* 0x0DF4 */ f32 shapePitchDelta;
    /* 0x0DF8 */ f32 shapeYawDelta;
    /* 0x0DFC */ f32 shapeRollDelta;
    /* 0x0E00 */ xyz_t worldAngleDelta;
    /* 0x0E0C */ s_xyz oldShapeAngle;
    /* 0x0E12 */ s_xyz oldWorldAngle;
    /* 0x0E18 */ xyz_t shadowPosition;
    /* 0x0E24 */ u8 unk_0E24[0xC];
    /* 0x0E30 */ xyz_t netPos;
    /* 0x0E3C */ u8 unk_0E3C[0x18];
    /* 0x0E54 */ s_xyz netAngle;
    /* 0x0E5A */ u8 unk_0E5A[2];
    /* 0x0E5C */ Actor* umbrellaActor;
    /* 0x0E60 */ u8 unk_0E60[4];
    /* 0x0E64 */ u8 unk_0E64;
    /* 0x0E65 */ u8 ableHandAllItemInDemo;
    /* 0x0E66 */ u8 unk_0E66[2];
    /* 0x0E68 */ u32 netCatchLabel;
    /* 0x0E6C */ s8 netCatchType;
    /* 0x0E6D */ u8 unk_0E6D[3];
    /* 0x0E70 */ Actor* netCatchLabelRequestTable[8];
    /* 0x0E90 */ s8 netCatchTypeRequestTable[8];
    /* 0x0E98 */ xyz_t netCatchPositionRequestTable[8];
    /* 0x0EF8 */ f32 netCatchRadiusRequestTable[8];
    /* 0x0F18 */ s32 netCatchRequestUseCount;
    /* 0x0F1C */ void* netCatchLabelRequestForce;
    /* 0x0F20 */ s8 netCatchTypeRequestForce;
    /* 0x0F21 */ u8 unk_0F21[3];
    /* 0x0F24 */ s32 netCatchInsectIndex;
    /* 0x0F28 */ Actor* fishingRodActor;
    /* 0x0F2C */ xyz_t rodTopPos;
    /* 0x0F38 */ xyz_t unk_0F38;
    /* 0x0F44 */ s32 unk_0F44;
    /* 0x0F48 */ u8 unk_0F48[4];
    /* 0x0F4C */ ClObjTris colliderTris1;
    /* 0x0F60 */ UNK_TYPE1 unk_0F60[0x44];
    /* 0x0FA4 */ ClObjTris colliderTris2;
    /* 0x0FB8 */ UNK_TYPE1 unk_0FB8[0x50];
    /* 0x1008 */ ClObjPipe colliderPipe;
    /* 0x1024 */ u8 unk_1024[0x10FC - 0x1024];
    /* 0x10FC */ s8 partTable[0x1117 - 0x10FC];
    /* 0x1117 */ s8 itemKind;
    /* 0x1118 */ s32 unk_1118;
    /* 0x111C */ xyz_t unk_111C;
    /* 0x1128 */ xyz_t unk_1128;
    /* 0x1134 */ s8 addressAbleDisplay;
    /* 0x1135 */ u8 unk_1135[7];
    /* 0x113C */ xyz_t forcePosition;
    /* 0x1148 */ s_xyz forceAngle;
    /* 0x114E */ u8 forcePositionAngleFlag;
    /* 0x114F */ u8 unk_114F[0x118C - 0x114F];
    /* 0x118C */ s32 pitfallFlag;
    /* 0x1190 */ f32 rippleTimer;
    /* 0x1194 */ s8 rippleFootIndex;
    /* 0x1195 */ u8 unk_1195[7];
    /* 0x119C */ xyz_t demoTargetPosition;
    /* 0x11A8 */ Actor* demoTargetActor;
    /* 0x11AC */ u16 unk_11AC;
    /* 0x11AE */ u8 unk_11AE[2];
    /* 0x11B0 */ s32 unk_11B0;
    /* 0x11B4 */ u16 unk_11B4;
    /* 0x11B6 */ u8 unk_11B6;
    /* 0x11B7 */ s8 unk_11B7;
    /* 0x11B8 */ u8 unk_11B8[0x122C - 0x11B8];
    /* 0x122C */ PlayerUnk122CFunc unk_122C;
    /* 0x1230 */ PlayerUnk1230Func unk_1230;
    /* 0x1234 */ PlayerUnk1234Func unk_1234;
    /* 0x1238 */ PlayerUnk1238Func unk_1238;
    /* 0x123C */ PlayerSetForcePositionAngleProc Set_force_position_angle_proc;
    /* 0x1240 */ UNK_TYPE1 unk_1240[4];
    /* 0x1244 */ SetMgrGetEndPosProc getEndPos;
    /* 0x1248 */ UNK_TYPE1 unk_1248[0x70];
    /* 0x12B8 */ s32 pressedAButton;
    /* 0x12BC */ s32 unk_12BC;
    /* 0x12C0 */ u16 itemInFront;
    /* 0x12C2 */ UNK_TYPE1 unk_12C2[0x2];
    /* 0x12C4 */ xyz_t forwardUtPos;
    /* 0x12D0 */ s8 updateSceneBGMode;
    /* 0x12D1 */ UNK_TYPE1 unk_12D4[0x7];
} Player; // size = 0x12D8

void Player_actor_ct(Actor* thisx, struct Game_Play* game_play);
void Player_actor_dt(Actor* thisx, struct Game_Play* game_play);
void Player_actor_move(Actor* thisx, struct Game_Play* game_play);
void Player_actor_draw(Actor* thisx, struct Game_Play* game_play);

#endif
