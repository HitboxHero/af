#include "c_keyframe.h"
#include "global.h"
#include "src/overlays/gamestates/ovl_play/m_play.h"
#include "m_field_info.h"
#include "m_common_data.h"
#include "sys_math3d.h"
#include "m_lib.h"
#include "sys_math_atan.h"
#include "libc64/math64.h"
#include "libc/math.h"
#include "m_player_lib.h"
#include "overlays/actors/player_actor/m_player.h"

extern xyz_t D_80102770_jp;
extern s32 D_80102834_jp[];

extern u16 func_80087D30_jp(s32, s32);
extern f32 func_80087ED0_jp(void);
extern f32 func_80088018_jp(void);
extern s32 mFI_LposInBKtoWpos(xyz_t*, xyz_t, s32, s32);

extern f32 func_8005FB18_jp(Game_Play*);
extern f32 func_8005FF3C_jp(Game_Play*, f32, s32);
extern void func_80060214_jp(Game_Play*, f32*, s_xyz*);


/* Native camera mode data. The unknown members remain untyped until the
 * remaining camera setup and update functions have been reconstructed. */
typedef union CameraMainData {
    struct {
        xyz_t startingCenterPos;
        f32 startingDistance;
        s_xyz startingDirection;
        xyz_t goalCenterPos;
        f32 goalDistance;
        s_xyz goalDirection;
        f32 goalDelta;
        f32 accelerationDelta;
        f32 brakingDelta;
        f32 nowDelta;
    } demo;
    struct {
        u32 flags;
        s32 lastIndoorDistanceAdditionIdx;
        s32 lastIndoorDirectionAdditionIdx;
        s32 morphCounter;
    } normal;
    struct {
        f32 timer;
        xyz_t startPos;
        xyz_t goalPos;
        f32 goalTime;
    } wade;
    struct {
        struct Actor* speaker;
        struct Actor* listener;
        xyz_t listenerPos;
        f32 cullTimer;
        u32 flags;
        xyz_t goalCenterPos;
    } talk;
    struct {
        s32 type;
        f32 cullTimer;
    } item;
    struct {
        xyz_t centerPos;
        xyz_t eyePos;
        f32 fovY;
        s32 morphCounter;
        f32 near;
        f32 far;
    } lock;
    struct {
        u32 flags;
        s32 morphCounter;
        xyz_t centerPos;
    } door;
    struct {
        xyz_t centerPos;
        s_xyz angle;
        f32 distance;
        s32 morphCounter;
        s32 mode;
        f32 cullTimer;
    } simple;
    struct {
        struct Actor* speaker;
        struct Actor* listener;
        f32 centerRatio;
        f32 cullTimer;
        s16 angleX;
        s16 angleY;
        f32 distance;
    } custTalk;
    struct {
        xyz_t startingCenterPos;
        xyz_t startingEyePos;
        xyz_t goalCenterPos;
        xyz_t goalEyePos;
        f32 slope0;
        f32 slope1;
        u32 flags;
        s32 nowDelta;
        s32 maxDelta;
    } inter;
    u8 unk[0x50];
} CameraMainData;

typedef struct CameraRequestTalk {
    struct Actor* speaker;
    struct Actor* listener;
    xyz_t listenerPos;
    u32 flags;
} CameraRequestTalk;

typedef union CameraRequestData {
    struct {
        xyz_t startingCenterPos;
        f32 startingDistance;
        s_xyz startingDirection;
        xyz_t goalCenterPos;
        f32 goalDistance;
        s_xyz goalDirection;
        f32 goalDelta;
        f32 accelerationDelta;
        f32 brakingDelta;
    } demo;
    struct {
        struct Actor* speaker;
        struct Actor* listener;
    } staffRoll;
    struct {
        xyz_t position;
        s32 flags;
    } normal;
    struct {
        xyz_t goalPos;
        f32 goalTime;
    } wade;
    CameraRequestTalk talk;
    struct {
        s32 type;
    } item;
    struct {
        struct Actor* doorActor;
        u32 flags;
    } door;
    struct {
        xyz_t centerPos;
        xyz_t eyePos;
        f32 fovY;
        s32 morphCounter;
        f32 near;
        f32 far;
    } lock;
    struct {
        xyz_t centerPos;
        s_xyz angle;
        f32 distance;
        s32 morphCounter;
        s32 mode;
    } simple;
    struct {
        struct Actor* speaker;
        struct Actor* listener;
        f32 centerRatio;
        s16 angleX;
        s16 angleY;
        f32 distance;
    } custTalk;
    struct {
        xyz_t startingCenterPos;
        xyz_t startingEyePos;
        xyz_t goalCenterPos;
        xyz_t goalEyePos;
        f32 slope0;
        f32 slope1;
        u32 flags;
        s32 morphCounter;
    } inter;
    u8 unk[0x48];
} CameraRequestData;

typedef struct NativeCamera2 {
    /* 0x000 */ xyz_t eye;
    /* 0x00C */ xyz_t center;
    /* 0x018 */ xyz_t up;
    /* 0x024 */ f32 fovY;
    /* 0x028 */ f32 aspectRatio;
    /* 0x02C */ f32 near;
    /* 0x030 */ f32 far;
    /* 0x034 */ f32 scale;
    /* 0x038 */ s_xyz direction;
    /* 0x03E */ s_xyz directionVelocity;
    /* 0x044 */ xyz_t movementVelocity;
    /* 0x050 */ f32 focusDistance;
    /* 0x054 */ f32 focusDistanceVelocity;
    /* 0x058 */ s32 indoorDistanceAdditionIdx;
    /* 0x05C */ s32 indoorDirectionAdditionIdx;
    /* 0x060 */ s32 nowMainIndex;
    /* 0x064 */ s32 lastMainIndex;
    /* 0x068 */ s32 requestedMainIndex;
    /* 0x06C */ s32 requestedMainIndexPriority;
    /* 0x070 */ s32 requestedMainIndexFlag;
    /* 0x074 */ u8 unk74[4];
    /* 0x078 */ CameraMainData mainData;
    /* 0x0C8 */ CameraRequestData requestData;
    /* 0x110 */ xyz_t micPos;
    /* 0x11C */ u32 flags;
    /* 0x120 */ xyz_t offsetEye;
    /* 0x12C */ xyz_t offsetCenter;
} NativeCamera2; // size = 0x138


/* Local typed view over the original 0x138-byte camera object;
 * keep the shared opaque declaration until IDO BSS ordering is resolved. */
#define CAMERA(play) ((NativeCamera2*)&(play)->camera)

typedef char NativeCamera_size_check[(sizeof(NativeCamera2) == 0x138) ? 1 : -1];
typedef char NativeCamera_main_offset[(offsetof(NativeCamera2, mainData) == 0x78) ? 1 : -1];
typedef char NativeCamera_request_offset[(offsetof(NativeCamera2, requestData) == 0xC8) ? 1 : -1];
typedef char NativeCamera_mic_offset[(offsetof(NativeCamera2, micPos) == 0x110) ? 1 : -1];
/* Game_Play uses native IDO alignment; the host GCC syntax checker has a different enclosing layout. */
#ifndef CC_CHECK
typedef char NativeCamera_play_offset[(offsetof(Game_Play, camera) == 0x1A60) ? 1 : -1];
#endif

enum {
    CAMERA2_PROCESS_STOP,
    CAMERA2_PROCESS_NORMAL,
    CAMERA2_PROCESS_WADE,
    CAMERA2_PROCESS_TALK,
    CAMERA2_PROCESS_DEMO,
    CAMERA2_PROCESS_ITEM,
    CAMERA2_PROCESS_LOCK,
    CAMERA2_PROCESS_DOOR,
    CAMERA2_PROCESS_SIMPLE,
    CAMERA2_PROCESS_CUST_TALK,
    CAMERA2_PROCESS_INTER,
    CAMERA2_PROCESS_STAFF_ROLL,
    CAMERA2_PROCESS_NUM
};

extern s_xyz D_8010F4AC_jp;
extern s8 D_80102810_jp[35];
extern s_xyz D_801028C0_jp;
extern Camera2 D_801028E0_jp;
typedef void (*CameraModeCallback)(Game_Play*);
extern CameraModeCallback D_80102A18_jp[CAMERA2_PROCESS_NUM];
extern CameraModeCallback D_80102A48_jp[CAMERA2_PROCESS_NUM];

s32 func_8005F4E4_jp(void);
void func_8005F5C8_jp(xyz_t*, f32, s16, s16, xyz_t*);
void func_8005F67C_jp(Game_Play*, xyz_t*, xyz_t*);
void func_8005F6E0_jp(Game_Play*);
void func_8005F934_jp(Game_Play*, const s_xyz*, s32);
void func_8005FD10_jp(Game_Play*, f32*);
void func_8005FB98_jp(Game_Play*, f32, f32*, f32*, f32*, f32*);
void func_8005FE9C_jp(Game_Play*, xyz_t*, s32);
void func_8005FF04_jp(Game_Play*, f32, s32);
void func_800603B4_jp(Game_Play*, f32, f32, xyz_t*, xyz_t*);
void func_8006052C_jp(Game_Play*);
s32 func_80060554_jp(Game_Play*, s32);
void func_80060574_jp(Game_Play*, s32, s32);
void func_80060D1C_jp(f32*, f32);
void Camera2_Talk_SetTalking_Cull(Game_Play*);
void func_80064F84_jp(Game_Play*);
void Math3DInDivPos2(xyz_t*, xyz_t*, f32, xyz_t*);
void func_8005F3DC_jp(Game_Play*);
void func_80060918_jp(Game_Play*, xyz_t*, f32, s_xyz*, s32);
void func_80063018_jp(Game_Play*, xyz_t*, s32);
void func_800630D8_jp(Game_Play*, xyz_t*, s32);
void func_80063144_jp(Game_Play*, f32, s32);
void func_80063170_jp(Game_Play*, f32, f32, s32);
void func_800631C0_jp(Game_Play*);

s32 func_800B5D34_jp(void);
f32 Math3DLength(xyz_t*, xyz_t*);
void func_8006058C_jp(Game_Play*, xyz_t*, xyz_t*);
s32 func_800627A0_jp(Game_Play*, const xyz_t*, f32, const s_xyz*, const xyz_t*, f32, const s_xyz*, f32, f32, f32, s32);
void func_80062098_jp(Game_Play*, xyz_t*);
void func_8006339C_jp(Game_Play*, s32);
void func_80063468_jp(Game_Play*, s32);
void func_8006358C_jp(Game_Play*);
void func_8005F9B4_jp(Game_Play*);
s32 func_800641F8_jp(Game_Play*, const xyz_t*, const xyz_t*, const xyz_t*, const xyz_t*, f32, f32, u32, s32, s32);


void func_80061104_jp(Game_Play*);
void func_80060FDC_jp(Game_Play*);
void func_80060DA8_jp(Game_Play*);
void func_80061134_jp(Game_Play*);
void func_80061DB0_jp(Game_Play*);
void func_80061E9C_jp(Game_Play*);
void func_80062B24_jp(Game_Play*);
void func_80062CD8_jp(Game_Play*);
void func_80062DD8_jp(Game_Play*);
void func_80062E00_jp(Game_Play*);
void func_800631EC_jp(Game_Play*);
void func_800635B8_jp(Game_Play*);
void func_80063608_jp(Game_Play*);
void func_80064028_jp(Game_Play*);
void func_800640FC_jp(Game_Play*);
void func_800644FC_jp(Game_Play*);
void func_80064B20_jp(Game_Play*);
void func_80062510_jp(Game_Play*, s32);
void func_80063CA0_jp(Game_Play*);
void func_80063D10_jp(Game_Play*);


extern s32 func_800615D4_jp(void*, xyz_t*);
extern s32 func_800617F8_jp(void*, xyz_t*);
void func_8005F390_jp(s16* current, s16 target, f32 factor) {
    s16 delta = target - *current;
    *current += (s16)(delta * factor);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/683030/func_8005F3DC_jp.s")

/* GameCube Camera2_InDoorCheck. */
s32 func_8005F4E4_jp(void) {
    u16 field = mFI_GetFieldId();
    if (FI_GET_TYPE(field) == FI_TO_FIELD_ID(FI_FIELDTYPE_NPC_ROOM, 0) ||
        FI_GET_TYPE(field) == FI_TO_FIELD_ID(FI_FIELDTYPE_ROOM, 0) ||
        FI_GET_TYPE(field) == FI_TO_FIELD_ID(FI_FIELDTYPE_PLAYER_ROOM, 0)) {
        return TRUE;
    }
    return FALSE;
}

s32 func_8005F528_jp(Game_Play* play) {
    if ((func_800B5D34_jp() == TRUE && CAMERA(play)->indoorDistanceAdditionIdx == 0) ||
        (common_data.save.sceneNo == 12 && CAMERA(play)->nowMainIndex == 3)) {
        return TRUE;
    }
    return FALSE;
}

/* GameCube Camera2_GetUnderBorderAdjust */
f32 func_8005F590_jp(void) {
    if (func_8005F4E4_jp()) {
        return 0.0f;
    }
    return -15.0f;
}

/* GameCube Camera2_PolaPosCalc; N64 uses binary-angle sine/cosine. */
void func_8005F5C8_jp(xyz_t* center, f32 dist, s16 invX, s16 invY, xyz_t* eye) {
    f32 distXZ;
    *eye = *center;
    eye->y += dist * sin_s(invX);
    distXZ = dist * cos_s(invX);
    eye->x += distXZ * sin_s(invY);
    eye->z += distXZ * cos_s(invY);
}

/* GameCube: Camera2_SetEyePos_fromCenterPosCalc. */
void func_8005F67C_jp(Game_Play* play, xyz_t* center, xyz_t* eye) {
    f32 dist = CAMERA(play)->focusDistance;
    s16 x = CAMERA(play)->direction.x + (u16)0x8000;
    s16 y = CAMERA(play)->direction.y + (u16)0x8000;
    func_8005F5C8_jp(center, dist, x, y, eye);
}

/* GameCube Camera2_SetEyePos_fromCenterPos */
void func_8005F6E0_jp(Game_Play* play) {
    func_8005F67C_jp(play, &CAMERA(play)->center, &CAMERA(play)->eye);
}

/* GameCube Camera2_MoveDirectionAngleXYZ_morph; native N64 parameters retained. */
void func_8005F704_jp(Game_Play* play,
                      const s_xyz* goal, s32 delta) {
    s_xyz* dir;
    s_xyz* velocity;
    NativeCamera2* camera = CAMERA(play);

    dir = &camera->direction;
    velocity = &camera->directionVelocity;

    if (delta == 0) {
        dir->x = goal->x;
        dir->y = goal->y;
        dir->z = goal->z;

        velocity->x = 0;
        velocity->y = 0;
        velocity->z = 0;
    } else {
        s_xyz last;
        f32 t = 1.0f / (f32)delta;

        last.x = dir->x;
        last.y = dir->y;
        last.z = dir->z;

        cKF_SkeletonInfo_subRotInterpolation(
            t, &dir->x, last.x, goal->x);
        cKF_SkeletonInfo_subRotInterpolation(
            t, &dir->y, last.y, goal->y);
        cKF_SkeletonInfo_subRotInterpolation(
            t, &dir->z, last.z, goal->z);

        velocity->x = dir->x - last.x;
        velocity->y = dir->y - last.y;
        velocity->z = dir->z - last.z;
    }
}

/* GameCube Camera2_MoveDirectionAngleXYZ; native N64 parameters retained. */
void func_8005F814_jp(Game_Play* play,
                      const s_xyz* goal, s32 delta) {
    NativeCamera2* camera = CAMERA(play);
    s_xyz* dir = &camera->direction;
    s_xyz* velocity = &camera->directionVelocity;

    if (delta != 0) {
        dir->x = goal->x;
        dir->y = goal->y;
        dir->z = goal->z;

        velocity->x = 0;
        velocity->y = 0;
        velocity->z = 0;
    } else {
        s_xyz last;

        last.x = dir->x;
        last.y = dir->y;
        last.z = dir->z;

        add_calc_short_angle2(
            &dir->x, goal->x, 0.1f, 22000, 200);
        add_calc_short_angle2(
            &dir->y, goal->y, 0.1f, 22000, 150);
        add_calc_short_angle2(
            &dir->z, goal->z, 0.1f, 22000, 300);

        velocity->x = dir->x - last.x;
        velocity->y = dir->y - last.y;
        velocity->z = dir->z - last.z;
    }
}

/* GameCube Camera2_SetDirectionAngleXYZ */
void func_8005F934_jp(Game_Play* play, const s_xyz* goal, s32 force) {
    NativeCamera2* camera = CAMERA(play);
    s_xyz* dir = &camera->direction;
    s_xyz* vel = &camera->directionVelocity;
    if (force) {
        *vel = D_8010F4AC_jp;
    } else {
        vel->x = goal->x - dir->x;
        vel->y = goal->y - dir->y;
        vel->z = goal->z - dir->z;
    }
    *dir = *goal;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/683030/func_8005F9B4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/683030/func_8005FB18_jp.s")

#define Camera2_GetBorderScale func_8005FB98_jp
void Camera2_GetBorderScale(Game_Play* play, f32 scale, f32* xMin, f32* xMax, f32* zMin, f32* zMax) {
    f32 xBound;
    f32 zBound;
    s32 bx;
    s32 bz;
    xyz_t entrance;
    f32 size;
    f32 adjustment;

    mFI_Wpos2BlockNum(&bx, &bz,
                      get_player_actor_withoutCheck(play)->actor.world.pos);

    mFI_LposInBKtoWpos(&entrance, D_80102770_jp, bx, bz);

    size = func_8005FB18_jp(play);
    xBound = func_80087ED0_jp() + (entrance.x - size * scale);
    *xMin = xBound;

    *xMax = func_8005FB18_jp(play) * scale + entrance.x;

    adjustment = func_8005F590_jp();
    size = func_8005FB18_jp(play);

    zBound = func_80088018_jp() + (entrance.z - (size + adjustment) * scale);
    *zMax = zBound;

    *zMin = (func_8005FB18_jp(play) + 40.0f) * scale +
            entrance.z;

    if (func_8005F4E4_jp()) {
        *zMin += -40.0f;
    }
}

/* GameCube Camera2_GetLongBorderScale */
void func_8005FD10_jp(Game_Play* play, f32* scale) {
    if (CAMERA(play)->flags & 1) {
        *scale = 1.5f;
    } else {
        *scale = 1.0f;
    }
}

/* GameCube Camera2_GetBorder */
void func_8005FD48_jp(Game_Play* play, f32* x0, f32* x1, f32* z0, f32* z1) {
    f32 scale;
    func_8005FD10_jp(play, &scale);
    func_8005FB98_jp(play, scale, x0, x1, z0, z1);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/683030/func_8005FDA0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/683030/func_8005FE9C_jp.s")

/* GameCube Camera2_SetDistancePosAndSpeed */
void func_8005FF04_jp(Game_Play* play, f32 end, s32 force) {
    NativeCamera2* camera = CAMERA(play);
    f32* distance = &camera->focusDistance;
    f32* velocity = &camera->focusDistanceVelocity;
    if (force) {
        *velocity = 0.0f;
    } else {
        *velocity = end - *distance;
    }
    *distance = end;
}

/* GameCube Camera2_MoveDistancePosAndSpeed; native frame constants. */
f32 func_8005FF3C_jp(Game_Play* play, f32 end, s32 force) {
    NativeCamera2* camera = CAMERA(play);
    f32* distance = &camera->focusDistance;
    f32* velocity = &camera->focusDistanceVelocity;
    f32 result = 0.0f;
    if (force) {
        *distance = end;
        *velocity = 0.0f;
    } else {
        f32 previous = *distance;
        result = add_calc(distance, end, 0.25f, 17.5f, 0.5f);
        *velocity = *distance - previous;
    }
    return result;
}

/* GameCube: Camera2_Get_PosBlockRatio. */
void func_8005FFCC_jp(Game_Play* play, xyz_t* pos, f32* x_ratio, f32* z_ratio) {
    f32 x0, x1, z1, z0;
    f32 x_center, z_center, x_r, z_l;
    *z_ratio = 0.0f;
    *x_ratio = 0.0f;
    func_8005FD48_jp(play, &x0, &x1, &z0, &z1);
    x_center = (x0 + x1) * 0.5f;
    z_center = (z0 + z1) * 0.5f;
    x_r = x_center - x1;
    z_l = z_center - z0;
    if (!IS_ZERO(x_r)) {
        *x_ratio = (pos->x - x_center) / x_r;
    } else {
        *x_ratio = 0.0f;
    }
    if (*x_ratio > 1.0f) *x_ratio = 1.0f;
    if (*x_ratio < -1.0f) *x_ratio = -1.0f;
    if (!IS_ZERO(z_l)) {
        *z_ratio = (pos->z - z_center) / z_l;
    } else {
        *z_ratio = 0.0f;
    }
    if (*z_ratio > 1.0f) *z_ratio = 1.0f;
    if (*z_ratio < -1.0f) *z_ratio = -1.0f;
}

/* GameCube Camera2_Normal_Swing; native angular scale. */
void func_80060154_jp(Game_Play* play, f32* distance, s_xyz* direction) {
    f32 xRatio;
    f32 zRatio;
    Player* player = get_player_actor_withoutCheck(play);
    xyz_t* pos = &player->actor.eye.pos;
    s32 blockX;
    s32 blockZ;
    func_8005FFCC_jp(play, pos, &xRatio, &zRatio);
    mFI_Wpos2BlockNum(&blockX, &blockZ, *pos);
    if (blockZ == 1 && zRatio < 0.0f) {
        direction->x += (s16)(500.0f * zRatio);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/683030/func_80060214_jp.s")

#define Camera2_SetPos_fromStartEnd func_800603B4_jp
void Camera2_SetPos_fromStartEnd(Game_Play* play, f32 nowTime, f32 endTime, xyz_t* start, xyz_t* end) {
    f32 distance;
    s_xyz direction;
    f32 percent = get_percent_forAccelBrake(nowTime, 0.0f, endTime, 0.59999996f, 17.4f);
    xyz_t* center = &CAMERA(play)->center;
    xyz_t* velocity = &CAMERA(play)->movementVelocity;
    f32 remaining = endTime - nowTime;
    xyz_t previous = *center;
    xyz_t goal;

    if (percent >= 1.0f) {
        goal = *end;
    } else {
        goal.x = start->x + percent * (end->x - start->x);
        goal.y = start->y + percent * (end->y - start->y);
        goal.z = start->z + percent * (end->z - start->z);
    }

    *center = goal;

    xyz_t_sub(&goal, &previous, velocity);

    func_80060214_jp(play, &distance, &direction);
    func_8005FF3C_jp(play, distance, FALSE);
    func_8005F704_jp(play, &direction, (s32)remaining);
    func_8005F6E0_jp(play);
    func_8005F9B4_jp(play);
}

/* GameCube Camera2_setup_main_Base */
void func_8006052C_jp(Game_Play* play) {
    CAMERA(play)->lastMainIndex = CAMERA(play)->nowMainIndex;
    CAMERA(play)->nowMainIndex = CAMERA(play)->requestedMainIndex;
    CAMERA(play)->requestedMainIndexFlag = FALSE;
}

/* GameCube getCamera2AngleY */
s16 func_80060548_jp(Game_Play* play) {
    return CAMERA(play)->direction.y;
}

/* GameCube Camera2_check_request_main_priority */
s32 func_80060554_jp(Game_Play* play, s32 priority) {
    return priority - CAMERA(play)->requestedMainIndexPriority;
}

/* GameCube Camera2_change_priority */
s32 func_80060564_jp(Game_Play* play, s32 priority) {
    CAMERA(play)->requestedMainIndexPriority = priority;
    return TRUE;
}

/* GameCube Camera2_request_main_index */
void func_80060574_jp(Game_Play* play, s32 index, s32 priority) {
    CAMERA(play)->requestedMainIndex = index;
    CAMERA(play)->requestedMainIndexPriority = priority;
    CAMERA(play)->requestedMainIndexFlag = TRUE;
}

/* GameCube Camera2_ChangeCameraPos_inBlock. */
void func_8006058C_jp(Game_Play* play, xyz_t* pos, xyz_t* endPos) {
    f32 x0;
    f32 x1;
    f32 z0;
    f32 z1;
    f32 x00;
    f32 x01;
    f32 z00;
    f32 z01;
    f32 scale;

    func_8005FD10_jp(play, &scale);
    func_8005FD48_jp(play, &x0, &x1, &z1, &z0);
    func_8005FB98_jp(play, 1.0f, &x00, &x01, &z01, &z00);
    *endPos = *pos;

    if (pos->x < x1) {
        if (pos->x < x1 - scale * func_8005FB18_jp(play)) {
            endPos->x = x1 - (1.0f + scale) * func_8005FB18_jp(play);
        } else if (endPos->x < x01) {
            endPos->x = x01;
        }
    } else if (pos->x > x0) {
        if (pos->x > x0 + scale * func_8005FB18_jp(play)) {
            endPos->x = x0 + (1.0f + scale) * func_8005FB18_jp(play);
        } else if (endPos->x > x00) {
            endPos->x = x00;
        }
    }

    if (pos->z < z1) {
        if (pos->z < z1 - scale * (func_8005FB18_jp(play) + 40.0f)) {
            endPos->z = (z1 - (func_8005FB18_jp(play) * (1.0f + scale)) - (40.0f * scale)) -
                        func_8005F590_jp();
        } else if (endPos->z < z01) {
            endPos->z = z01;
        }
    } else if (pos->z > z0) {
        if (pos->z > scale * (func_8005FB18_jp(play) + func_8005F590_jp() + z0)) {
            endPos->z = (z0 + func_8005FB18_jp(play) * (1.0f + scale) + 40.0f) +
                        scale * func_8005F590_jp();
        } else if (endPos->z > z00) {
            endPos->z = z00;
        }
    }
}

/* GameCube Camera2_getEyePos_p */
xyz_t* func_800608C8_jp(void) {
    Game_Play* play = (Game_Play*)gamePT;
    return &CAMERA(play)->eye;
}

xyz_t* Camera2_getCenterPos_p(void) {
    Game_Play* play = (Game_Play*)gamePT;
    return &CAMERA(play)->center;
}

f32* func_800608F0_jp(void) {
    Game_Play* play = (Game_Play*)gamePT;
    return &CAMERA(play)->focusDistance;
}

s_xyz* func_80060904_jp(void) {
    Game_Play* play = (Game_Play*)gamePT;
    return &CAMERA(play)->direction;
}

/* GameCube Camera2_SetCameraParameter; native argument order. */
void func_80060918_jp(Game_Play* play, xyz_t* center, f32 dist, s_xyz* dir, s32 force) {
    func_8005FE9C_jp(play, center, force);
    func_8005FF04_jp(play, dist, force);
    func_8005F934_jp(play, dir, force);
    func_8005F6E0_jp(play);
}

s32 Camera2_CheckCullingMode(void) {
    Game_Play* play = (Game_Play*)gamePT;
    NativeCamera2* camera = CAMERA(play);
    s32 index = camera->nowMainIndex;
    if (index == 3) {
        if (camera->mainData.talk.cullTimer >= 7.5f) {
            return TRUE;
        }
    } else if (index == 5) {
        if (camera->mainData.item.cullTimer >= 3.0f) {
            return TRUE;
        }
    } else if (index == 7) {
        if (camera->mainData.door.morphCounter < 35) {
            return TRUE;
        }
    } else if (index == 9) {
        if (camera->mainData.custTalk.cullTimer >= 7.5f) {
            return TRUE;
        }
    } else if (index == 8) {
        if (camera->mainData.simple.mode == 1 && camera->mainData.simple.cullTimer >= 3.0f) {
            return TRUE;
        }
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/683030/func_80060A6C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/683030/Camera2_CheckEnterCullingArea.s")

void Camera2_ClearActorTalking_Cull(Game_Play* play) {
    s32 i;
    ActorListEntry* list = play->actorInfo.actorLists;
    for (i = 0; i < ACTOR_PART_MAX; i++) {
        Actor* actor = list->head;
        list++;
        while (actor != NULL) {
            actor->unk_148 = 0;
            actor = actor->next;
        }
    }
}

/* GameCube Camera2_AddCullTimer */
void func_80060D1C_jp(f32* timer, f32 max) {
    *timer += 1.0f;
    if (*timer > max) {
        *timer = max;
    }
}

/* GameCube Camera2_Check_main_index */
s32 func_80060D58_jp(Game_Play* play, s32 index) {
    return CAMERA(play)->nowMainIndex == index;
}

xyz_t* Camera2_getMicPos_p(Game_Play* play) {
    return &CAMERA(play)->micPos;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/683030/func_80060D78_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/683030/func_80060DA8_jp.s")

/* GameCube Camera2_sound_Set_Ground */
void func_80060FDC_jp(Game_Play* play) {
}

/* GameCube Camera2_process_other_func2 */
void func_80060FE8_jp(Game_Play* play) {
}

/* Native empty mode function */
void func_80060FF4_jp(Game_Play* play) {
}

/* Native empty mode function */
void func_80061000_jp(Game_Play* play) {
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/683030/func_8006100C_jp.s")

/* GameCube Camera2_setup_main_Wade */
void func_8006109C_jp(Game_Play* play) {
    CAMERA(play)->mainData.wade.timer = 0.0f;
    CAMERA(play)->mainData.wade.startPos = CAMERA(play)->center;
    CAMERA(play)->mainData.wade.goalPos = CAMERA(play)->requestData.wade.goalPos;
    CAMERA(play)->mainData.wade.goalTime = CAMERA(play)->requestData.wade.goalTime;
    func_8006052C_jp(play);
    CAMERA(play)->requestedMainIndexPriority = 9;
}

/* GameCube Camera2_SetPos_Wade; native argument order. */
void func_80061104_jp(Game_Play* play) {
    NativeCamera2* camera = CAMERA(play);
    func_800603B4_jp(play, camera->mainData.wade.timer, camera->mainData.wade.goalTime,
                    &camera->mainData.wade.startPos, &camera->mainData.wade.goalPos);
}

/* GameCube Camera2_request_proc_index_fromWade */
void func_80061134_jp(Game_Play* play) {
    CAMERA(play)->mainData.wade.timer += 1.0f;
    if (CAMERA(play)->mainData.wade.timer > CAMERA(play)->mainData.wade.goalTime) {
        CAMERA(play)->requestedMainIndexPriority = 0;
        Camera2_request_main_normal(play, 0, 5);
    }
}

/* GameCube Camera2_main_Wade */
void func_80061188_jp(Game_Play* play) {
    func_80061104_jp(play);
    func_80060FDC_jp(play);
    func_80060DA8_jp(play);
    func_80061134_jp(play);
    func_80064F84_jp(play);
}

s32 Camera2_request_main_talk(Game_Play* play, Actor* speaker, Actor* listener, s32 priority) {
    if (func_80060554_jp(play, priority) > 0) {
        CameraRequestTalk* request = &CAMERA(play)->requestData.talk;
        CAMERA(play)->requestData.talk.speaker = speaker;
        CAMERA(play)->requestData.talk.listener = listener;
        if (listener != NULL) {
            request->listenerPos = listener->eye.pos;
        } else {
            request->listenerPos = ZeroVec;
        }
        request->flags = 0;
        func_80060574_jp(play, CAMERA2_PROCESS_TALK, priority);
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/683030/func_80061280_jp.s")

/* GameCube Camera2_setup_main_Talk */
void func_8006136C_jp(Game_Play* play) {
    CAMERA(play)->mainData.talk.speaker = CAMERA(play)->requestData.talk.speaker;
    CAMERA(play)->mainData.talk.listener = CAMERA(play)->requestData.talk.listener;
    CAMERA(play)->mainData.talk.listenerPos = CAMERA(play)->requestData.talk.listenerPos;
    CAMERA(play)->mainData.talk.cullTimer = 0.0f;
    CAMERA(play)->mainData.talk.flags = (CAMERA(play)->requestData.talk.flags & 1) ? 2 : 0;
    func_8006052C_jp(play);
    CAMERA(play)->requestedMainIndexPriority = 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/683030/func_800613DC_jp.s")

#define mCoBG_UtNum2BgAttr func_8007246C_jp
#define mCoBG_UtNum2UtCenterY func_8007249C_jp
#define mCoBG_CheckCliffAttr func_80073784_jp
extern s32 mCoBG_UtNum2BgAttr(s32 ux, s32 uz);
extern f32 mCoBG_UtNum2UtCenterY(s32 ux, s32 uz);
extern s32 mCoBG_CheckCliffAttr(u32 attr);

/* GameCube role: Camera2_TalkCheckCliffLRRange. */
s32 func_800614E8_jp(Game_Play* play UNUSED, s32 leftX,
                     s32 rightX, s32 z, f32 height) {
    s32 i;

    for (i = leftX; i < rightX + 1; i++) {
        u32 attr = mCoBG_UtNum2BgAttr(i, z);
        f32 centerY = mCoBG_UtNum2UtCenterY(i, z);

        if ((mCoBG_CheckCliffAttr(attr) &&
             centerY > height + 30.0f) ||
            centerY > height + 230.0f) {
            return TRUE;
        }
    }

    return FALSE;
}

/* GameCube Camera2_Talk_CheckCliffLR; native forward terrain probe. */
s32 func_800615D4_jp(void* context, xyz_t* pos) {
    s32 leftX;
    s32 rightX;
    s32 utX;
    s32 utZ;

    mFI_Wpos2UtNum(&utX, &utZ, *pos);
    leftX = utX - 4;
    if (leftX < 0) {
        leftX = 0;
    }
    rightX = utX + 4;

    if (func_800614E8_jp(context, leftX, rightX, utZ, pos->y) ||
        func_800614E8_jp(context, leftX, rightX, utZ + 3, pos->y) ||
        func_800614E8_jp(context, leftX, rightX, utZ + 6, pos->y)) {
        return TRUE;
    }
    return FALSE;
}

/* Native conversation camera checks lower terrain and adjacent cliff units. */
s32 func_800616C0_jp(Game_Play* play UNUSED, s32 leftX,
                     s32 rightX, s32 z, f32 height) {
    s32 i;

    if (z < 0) {
        return FALSE;
    }

    for (i = leftX; i < rightX + 1; i++) {
        u32 attr = mCoBG_UtNum2BgAttr(i, z);
        f32 centerY = mCoBG_UtNum2UtCenterY(i, z);
        s32 previousX = i - 1;

        if (previousX < 0) {
            previousX = 0;
        }

        if ((mCoBG_CheckCliffAttr(attr) &&
             (mCoBG_UtNum2UtCenterY(previousX, z) - height < -30.0f ||
              mCoBG_UtNum2UtCenterY(i + 1, z) - height < -30.0f)) ||
            centerY - height < -110.0f) {
            return TRUE;
        }
    }

    return FALSE;
}

/* Native complementary backward terrain probe. */
s32 func_800617F8_jp(void* context, xyz_t* pos) {
    s32 leftX;
    s32 rightX;
    s32 utX;
    s32 utZ;

    mFI_Wpos2UtNum(&utX, &utZ, *pos);
    leftX = utX - 5;
    if (leftX < 0) {
        leftX = 0;
    }
    rightX = utX + 5;

    if (func_800616C0_jp(context, leftX, rightX, utZ, pos->y) ||
        func_800616C0_jp(context, leftX, rightX, utZ - 3, pos->y) ||
        func_800616C0_jp(context, leftX, rightX, utZ - 6, pos->y)) {
        return TRUE;
    }
    return FALSE;
}

s32 func_800618E4_jp(Game_Play* play) {
    struct Player* player = get_player_actor_withoutCheck(play);
    s32 bx;
    s32 bz;
    u16 block;
    s32 i;

    if (mFI_Wpos2BlockNum(&bx, &bz, player->actor.world.pos)) {
        block = func_80087D30_jp(bx, bz);

        if (block != 0xEA) {
            for (i = 0; i < 35; i++) {
                if (block == D_80102834_jp[i]) {
                    return TRUE;
                }
            }
        }
    }

    return FALSE;
}

s32 func_800619FC_jp(void* context, xyz_t* pos) {
    s32 bx;
    s32 bz;
    s32 ux;
    s32 uz;

    if (func_8005F4E4_jp()) {
        return 0;
    }

    mFI_Wpos2BkandUtNuminBlock(&bx, &bz, &ux, &uz, *pos);

    if (func_800615D4_jp(context, pos)) {
        return 1;
    }

    return 0;
}

s32 func_80061A80_jp(void* context, xyz_t* pos) {
    s32 bx;
    s32 bz;
    s32 ux;
    s32 uz;

    if (func_8005F4E4_jp()) {
        return 0;
    }

    mFI_Wpos2BkandUtNuminBlock(&bx, &bz, &ux, &uz, *pos);

    if (func_800617F8_jp(context, pos)) {
        return 1;
    }

    return 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/683030/func_80061B04_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/683030/func_80061C2C_jp.s")

extern void func_800613DC_jp(Game_Play*, Actor*, Actor*, f32);
extern void func_80061C2C_jp(Game_Play*, Actor*, Actor*,
                             f32, s_xyz*);

/* GameCube role: Camera2_SetPos_Talk. */
void func_80061DB0_jp(Game_Play* play) {
    NativeCamera2* camera = CAMERA(play);
    Actor* speaker = camera->mainData.talk.speaker;
    Actor* listener = camera->mainData.talk.listener;
    CameraMainData* data = &camera->mainData;
    f32 distance;
    s_xyz direction;

    if (speaker != NULL || listener != NULL) {
        if (speaker == NULL || listener == NULL) {
            distance = 0.0f;
        } else {
            distance = search_position_distance(
                &speaker->world.pos, &listener->world.pos);
        }

        if (data->talk.flags & 2) {
            distance = search_position_distance(
                &speaker->world.pos, &data->talk.listenerPos);
        }

        func_800613DC_jp(play, speaker, listener, distance);
        func_80061C2C_jp(play, speaker, listener,
                         distance, &direction);
        func_8005F814_jp(play, &direction, 0);
        func_8005F6E0_jp(play);
        func_8005F9B4_jp(play);
    }
}

/* GameCube Camera2_Talk_AddCullTimer */
void func_80061E9C_jp(Game_Play* play) {
    func_80060D1C_jp(&CAMERA(play)->mainData.talk.cullTimer, 7.5f);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/683030/Camera2_Talk_SetTalking_Cull.s")

/* GameCube Camera2_main_Talk */
void func_80062000_jp(Game_Play* play) {
    func_80061DB0_jp(play);
    func_80060FDC_jp(play);
    func_80060DA8_jp(play);
    func_80061E9C_jp(play);
    Camera2_Talk_SetTalking_Cull(play);
    func_80064F84_jp(play);
}

void func_80062054_jp(Game_Play* play, f32* distance, s_xyz* dir) {
    if ((CAMERA(play)->mainData.normal.flags & 1) || (CAMERA(play)->flags & 1)) {
        *distance *= 1.5f;
    }
}

/* GameCube Camera2_main_Normal_SetEndCenterPos_fromPlayer. */
void func_80062098_jp(Game_Play* play, xyz_t* endCenter) {
    extern f32 D_FLT_8010277C_jp[];
    Player* player = get_player_actor_withoutCheck(play);
    xyz_t* eye = &player->actor.eye.pos;
    f32 borderX0;
    f32 borderX1;
    f32 borderZ1;
    f32 borderZ0;
    NativeCamera2* camera = CAMERA(play);
    f32 scale;

    func_8005FD10_jp(play, &scale);

    if (func_8005F4E4_jp()) {
        s32 distIdx = camera->indoorDistanceAdditionIdx;
        s32 dirIdx = camera->indoorDirectionAdditionIdx;
        scale *= (620.0f + D_FLT_8010277C_jp[distIdx]) / 620.0f;

        if (dirIdx == 0 || dirIdx == 2) {
            scale *= 0.8f;
        }
        if (distIdx == 2) {
            scale *= 0.88f;
        }
    }

    func_8005FB98_jp(play, scale, &borderX0, &borderX1, &borderZ0, &borderZ1);
    *endCenter = *eye;
    if (camera->flags & 1) {
        f32 zMid = (borderZ0 + borderZ1) * 0.5f;
        f32 zLeft = zMid - borderZ0;
        f32 zScale;

        if (!(fabsf(zLeft) < 0.008f)) {
            zScale = (endCenter->z - zMid) / zLeft;
        } else {
            zScale = 0.0f;
        }
        endCenter->z = zMid + (zScale * zLeft) * 0.25f;
    }

    if (func_80087ED0_jp() < 330.0f * scale || borderX0 < borderX1) {
        endCenter->x = (borderX0 + borderX1) * 0.5f;
    } else if (endCenter->x > borderX0) {
        endCenter->x = borderX0;
    } else if (endCenter->x < borderX1) {
        endCenter->x = borderX1;
    }

    if (func_80088018_jp() < 250.0f * scale || borderZ1 < borderZ0) {
        endCenter->z = (borderZ0 + borderZ1) * 0.5f;
    } else if (endCenter->z < borderZ0) {
        endCenter->z = borderZ0;
    } else if (endCenter->z > borderZ1) {
        endCenter->z = borderZ1;
    }

    if (func_8005F4E4_jp()) {
        endCenter->y = 73.0f;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/683030/func_80062388_jp.s")

#define Camera2_MoveDistancePosAndSpeedVParam func_80062410_jp

s32 Camera2_MoveDistancePosAndSpeedVParam(Game_Play* play, f32 goal) {
    f32 current = CAMERA(play)->focusDistance;
    CAMERA(play)->focusDistance += (goal - current) * 0.2f;
    CAMERA(play)->focusDistanceVelocity = CAMERA(play)->focusDistance - current;
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/683030/func_8006244C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/683030/func_80062510_jp.s")

void func_80062644_jp(Game_Play* play) {
    s32 main = CAMERA(play)->nowMainIndex;
    u32* flags = &CAMERA(play)->mainData.normal.flags;
    if (main == 1) {
        *flags |= 1;
    }
}

void func_80062668_jp(Game_Play* play) {
    s32 main = CAMERA(play)->nowMainIndex;
    u32* flags = &CAMERA(play)->mainData.normal.flags;
    if (main == 1) {
        *flags &= ~1U;
    }
}

s32 Camera2_request_main_normal(Game_Play* play, s32 flags, s32 priority) {
    if (func_80060554_jp(play, priority) > 0) {
        CAMERA(play)->requestData.normal.flags = flags;
        func_80060574_jp(play, CAMERA2_PROCESS_NORMAL, priority);
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/683030/func_800626E4_jp.s")

/* GameCube Camera2_main_Normal */
void func_80062760_jp(Game_Play* play) {
    func_80062510_jp(play, FALSE);
    func_80060FDC_jp(play);
    func_80060DA8_jp(play);
    func_80064F84_jp(play);
}

/* GameCube Camera2_request_main_demo */
s32 func_800627A0_jp(Game_Play* play, const xyz_t* startCenter, f32 startDist, const s_xyz* startDir,
                    const xyz_t* goalCenter, f32 goalDist, const s_xyz* goalDir,
                    f32 goalDelta, f32 accelDelta, f32 brakingDelta, s32 priority) {
    if (func_80060554_jp(play, priority) > 0) {
        CAMERA(play)->requestData.demo.startingCenterPos = *startCenter;
        CAMERA(play)->requestData.demo.startingDistance = startDist;
        CAMERA(play)->requestData.demo.startingDirection = *startDir;
        CAMERA(play)->requestData.demo.goalCenterPos = *goalCenter;
        CAMERA(play)->requestData.demo.goalDistance = goalDist;
        CAMERA(play)->requestData.demo.goalDirection = *goalDir;
        CAMERA(play)->requestData.demo.goalDelta = goalDelta;
        CAMERA(play)->requestData.demo.accelerationDelta = accelDelta;
        CAMERA(play)->requestData.demo.brakingDelta = brakingDelta;
        func_80060574_jp(play, CAMERA2_PROCESS_DEMO, priority);
        return TRUE;
    }
    return FALSE;
}

/* GameCube Camera2_request_main_demo_fromNowPos; native argument order. */
s32 func_80062888_jp(Game_Play* play, const xyz_t* center, f32 dist, const s_xyz* dir,
                    f32 goalDelta, f32 accelDelta, f32 brakingDelta, s32 priority) {
    return func_800627A0_jp(play, &CAMERA(play)->center, CAMERA(play)->focusDistance,
                          &CAMERA(play)->direction, center, dist, dir,
                          goalDelta, accelDelta, brakingDelta, priority);
}

/* GameCube Camera2_request_main_demo_fromNowPos2 */
s32 func_800628F0_jp(Game_Play* play, const xyz_t* center, f32 goal_delta, f32 accel_delta,
                    f32 braking_delta, s32 priority) {
    return func_800627A0_jp(play, &CAMERA(play)->center, CAMERA(play)->focusDistance,
                          &CAMERA(play)->direction, center, 620.0f, &D_801028C0_jp,
                          goal_delta, accel_delta, braking_delta, priority);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/683030/func_8006295C_jp.s")

#define Camera2_SetPos_Demo func_80062B24_jp

void Camera2_SetPos_Demo(Game_Play* play) {
    extern void func_8006295C_jp(Game_Play*, xyz_t*, f32*, s_xyz*);
    xyz_t center;
    f32 distance;
    s_xyz direction;
    func_8006295C_jp(play, &center, &distance, &direction);
    func_80060918_jp(play, &center, distance, &direction, FALSE);
    func_8005F9B4_jp(play);
}

/* GameCube Camera2_main_Demo */
void func_80062B74_jp(Game_Play* play) {
    func_80062B24_jp(play);
    func_80064F84_jp(play);
}

/* GameCube Camera2_setup_main_Demo */
void func_80062BA0_jp(Game_Play* play) {
    NativeCamera2* camera = CAMERA(play);
    CameraMainData* mainData = &camera->mainData;
    mainData->demo.nowDelta = 0.0f;
    mainData->demo.startingCenterPos = CAMERA(play)->requestData.demo.startingCenterPos;
    mainData->demo.startingDistance = CAMERA(play)->requestData.demo.startingDistance;
    mainData->demo.startingDirection = CAMERA(play)->requestData.demo.startingDirection;
    mainData->demo.goalCenterPos = CAMERA(play)->requestData.demo.goalCenterPos;
    mainData->demo.goalDistance = CAMERA(play)->requestData.demo.goalDistance;
    mainData->demo.goalDirection = CAMERA(play)->requestData.demo.goalDirection;
    mainData->demo.goalDelta = CAMERA(play)->requestData.demo.goalDelta;
    mainData->demo.accelerationDelta = CAMERA(play)->requestData.demo.accelerationDelta;
    mainData->demo.brakingDelta = CAMERA(play)->requestData.demo.brakingDelta;
    func_80060918_jp(play, &mainData->demo.startingCenterPos, mainData->demo.startingDistance,
                    &mainData->demo.startingDirection, TRUE);
    func_8005F9B4_jp(play);
    func_8006052C_jp(play);
    CAMERA(play)->requestedMainIndexPriority = 0;
}

s32 Camera2_request_main_item(Game_Play* play, s32 type, s32 priority) {
    if (func_80060554_jp(play, priority) > 0) {
        CAMERA(play)->requestData.item.type = type;
        func_80060574_jp(play, CAMERA2_PROCESS_ITEM, priority);
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/683030/func_80062CD8_jp.s")

/* GameCube Camera2_Item_AddCullTimer */
void func_80062DD8_jp(Game_Play* play) {
    func_80060D1C_jp(&CAMERA(play)->mainData.item.cullTimer, 3.0f);
}

/* GameCube Camera2_Item_SetTalking_Cull */
void func_80062E00_jp(Game_Play* play) {
    Camera2_Talk_SetTalking_Cull(play);
}

/* GameCube Camera2_main_Item */
void func_80062E20_jp(Game_Play* play) {
    func_80062CD8_jp(play);
    func_80060FDC_jp(play);
    func_80060DA8_jp(play);
    func_80062DD8_jp(play);
    func_80062E00_jp(play);
    func_80064F84_jp(play);
}

/* GameCube Camera2_setup_main_Item */
void func_80062E74_jp(Game_Play* play) {
    s32 type = CAMERA(play)->requestData.item.type;
    CAMERA(play)->mainData.item.type = type;
    CAMERA(play)->mainData.item.cullTimer = 0.0f;
    func_8006052C_jp(play);
    CAMERA(play)->requestedMainIndexPriority = 0;
}

/* GameCube Camera2_request_main_lock */
s32 func_80062EA8_jp(Game_Play* play, const xyz_t* center, const xyz_t* eye, f32 fovY,
                    s32 morphCounter, f32 near, f32 far, s32 priority) {
    if (func_80060554_jp(play, priority) > 0) {
        CAMERA(play)->requestData.lock.centerPos = *center;
        CAMERA(play)->requestData.lock.eyePos = *eye;
        CAMERA(play)->requestData.lock.fovY = fovY;
        CAMERA(play)->requestData.lock.morphCounter = morphCounter;
        CAMERA(play)->requestData.lock.near = near;
        CAMERA(play)->requestData.lock.far = far;
        func_80060574_jp(play, CAMERA2_PROCESS_LOCK, priority);
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/683030/func_80062F50_jp.s")

/* GameCube Camera2_setup_main_Lock */
void func_80062FAC_jp(Game_Play* play) {
    CAMERA(play)->mainData.lock.centerPos = CAMERA(play)->requestData.lock.centerPos;
    CAMERA(play)->mainData.lock.eyePos = CAMERA(play)->requestData.lock.eyePos;
    CAMERA(play)->mainData.lock.fovY = CAMERA(play)->requestData.lock.fovY;
    CAMERA(play)->mainData.lock.morphCounter = CAMERA(play)->requestData.lock.morphCounter;
    CAMERA(play)->mainData.lock.near = CAMERA(play)->requestData.lock.near;
    CAMERA(play)->mainData.lock.far = CAMERA(play)->requestData.lock.far;
    func_8006052C_jp(play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/683030/func_80063018_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/683030/func_800630D8_jp.s")

/* GameCube Camera2_Lock_SetFovy */
void func_80063144_jp(Game_Play* play, f32 fov, s32 step) {
    inter_float(&CAMERA(play)->fovY, fov, step);
}

/* GameCube Camera2_Lock_SetNearFar */
void func_80063170_jp(Game_Play* play, f32 near, f32 far, s32 step) {
    inter_float(&CAMERA(play)->near, near, step);
    inter_float(&CAMERA(play)->far, far, step);
}

void func_800631C0_jp(Game_Play* play) {
    NativeCamera2* camera = CAMERA(play);
    if (CAMERA(play)->mainData.lock.morphCounter <= 0) {
        CAMERA(play)->mainData.lock.morphCounter = 0;
    } else {
        camera->mainData.lock.morphCounter--;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/683030/func_800631EC_jp.s")

/* GameCube Camera2_main_Lock */
void func_8006328C_jp(Game_Play* play) {
    func_800631EC_jp(play);
    func_80060FDC_jp(play);
    func_80060DA8_jp(play);
    func_80064F84_jp(play);
}

s32 Camera2_request_main_door(Game_Play* play, Actor* doorActor, u32 flags, s32 priority) {
    if (doorActor == NULL) {
        return FALSE;
    } else if (func_80060554_jp(play, priority) > 0) {
        CAMERA(play)->requestData.door.doorActor = doorActor;
        CAMERA(play)->requestData.door.flags = flags;
        func_80060574_jp(play, CAMERA2_PROCESS_DOOR, priority);
        return TRUE;
    } else {
        return FALSE;
    }
}

/* GameCube Camera2_setup_main_Door; native half-rate morph count. */
void func_8006333C_jp(Game_Play* play) {
    CAMERA(play)->mainData.door.flags = CAMERA(play)->requestData.door.flags;
    CAMERA(play)->mainData.door.centerPos = CAMERA(play)->requestData.door.doorActor->eye.pos;
    if (CAMERA(play)->mainData.door.flags & 1) {
        CAMERA(play)->mainData.door.morphCounter = 70;
    } else {
        CAMERA(play)->mainData.door.morphCounter = 0;
        CAMERA(play)->requestedMainIndexPriority = 0;
    }
    func_8006052C_jp(play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/683030/func_8006339C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/683030/func_80063468_jp.s")

void func_8006358C_jp(Game_Play* play) {
    NativeCamera2* camera = CAMERA(play);
    if (CAMERA(play)->mainData.door.morphCounter <= 0) {
        CAMERA(play)->mainData.door.morphCounter = 0;
    } else {
        camera->mainData.door.morphCounter--;
    }
}

void func_800635B8_jp(Game_Play* play) {
    NativeCamera2* camera = CAMERA(play);
    s32 count = camera->mainData.door.morphCounter;
    func_8006339C_jp(play, count);
    func_80063468_jp(play, count);
    func_8006358C_jp(play);
    func_8005F9B4_jp(play);
}

/* GameCube Camera2_Door_SetTalking_Cull */
void func_80063608_jp(Game_Play* play) {
    Camera2_Talk_SetTalking_Cull(play);
}

/* GameCube Camera2_main_Door */
void func_80063628_jp(Game_Play* play) {
    func_800635B8_jp(play);
    func_80060FDC_jp(play);
    func_80060DA8_jp(play);
    func_80063608_jp(play);
    func_80064F84_jp(play);
}

s32 func_80063674_jp(Game_Play* play, const xyz_t* pos,
                     const s_xyz* dir, f32 dist,
                     s32 morphCounter, s32 mode, s32 priority) {
    if (func_80060554_jp(play, priority) > 0) {
        CAMERA(play)->requestData.simple.centerPos = *pos;
        CAMERA(play)->requestData.simple.angle = *dir;
        CAMERA(play)->requestData.simple.distance = dist;
        CAMERA(play)->requestData.simple.morphCounter = morphCounter;
        CAMERA(play)->requestData.simple.mode = mode;
        func_80060574_jp(play, CAMERA2_PROCESS_SIMPLE, priority);
    }

    return FALSE;
}


s32 Camera2_request_main_simple_kirin(Game_Play* play, xyz_t* center, s32 priority) {
    xyz_t pos;
    s_xyz dir;
    f32 dist;
    Camera2_main_Simple_AngleDistStd(play, &dir, &dist);
    dir.x += -1000;
    dir.y += 2000;
    pos.x = center->x + -45.0f;
    pos.y = center->y;
    pos.z = center->z + -105.0f;
    return func_80063674_jp(play, &pos, &dir, dist * 0.8f, 10, 1, priority);
}

/* GameCube: Camera2_request_main_simple_fishing. */
s32 func_800637C8_jp(Game_Play* play, const xyz_t* player_pos, const xyz_t* bobber_pos, s32 priority) {
    xyz_t center;
    s_xyz dir;
    f32 dist;
    f32 dist_mult = 1.0f;
    Camera2_main_Simple_AngleDistStd(play, &dir, &dist);
    if (player_pos->y - bobber_pos->y > 70.0f) {
        dist_mult = 1.15f;
        center.x = player_pos->x * 0.55f + bobber_pos->x * 0.45f;
        center.y = player_pos->y * 0.55f + bobber_pos->y * 0.45f;
        center.z = player_pos->z * 0.55f + bobber_pos->z * 0.45f;
    } else {
        center.x = player_pos->x * 0.65f + bobber_pos->x * 0.35f;
        center.y = player_pos->y * 0.65f + bobber_pos->y * 0.35f;
        center.z = player_pos->z * 0.65f + bobber_pos->z * 0.35f;
    }
    return Camera2_request_main_simple(play, &center, &dir, dist * dist_mult, 20, priority);
}

/* GameCube Camera2_request_main_simple_fishing_return */
s32 func_8006393C_jp(Game_Play* play, const xyz_t* playerPos, s32 priority) {
    xyz_t center;
    s_xyz dir;
    f32 dist;
    func_80062098_jp(play, &center);
    Camera2_main_Simple_AngleDistStd(play, &dir, &dist);
    return Camera2_request_main_simple(play, &center, &dir, dist, 15, priority);
}

s32 Camera2_request_main_simple(Game_Play* play, xyz_t* pos, s_xyz* dir, f32 dist,
                                    s32 morphCounter, s32 priority) {
    if (func_80060554_jp(play, priority) > 0) {
        CAMERA(play)->requestData.simple.centerPos = *pos;
        CAMERA(play)->requestData.simple.angle = *dir;
        CAMERA(play)->requestData.simple.distance = dist;
        CAMERA(play)->requestData.simple.morphCounter = morphCounter;
        CAMERA(play)->requestData.simple.mode = 0;
        func_80060574_jp(play, CAMERA2_PROCESS_SIMPLE, priority);
    }
    /* The original N64 routine returns false even when the request is queued. */
    return FALSE;
}

/* GameCube Camera2_setup_main_Simple */
void func_80063A34_jp(Game_Play* play) {
    CAMERA(play)->mainData.simple.centerPos = CAMERA(play)->requestData.simple.centerPos;
    CAMERA(play)->mainData.simple.angle = CAMERA(play)->requestData.simple.angle;
    CAMERA(play)->mainData.simple.distance = CAMERA(play)->requestData.simple.distance;
    CAMERA(play)->mainData.simple.morphCounter = CAMERA(play)->requestData.simple.morphCounter;
    CAMERA(play)->mainData.simple.mode = CAMERA(play)->requestData.simple.mode;
    CAMERA(play)->mainData.simple.cullTimer = 0.0f;
    func_8006052C_jp(play);
}

extern const s_xyz D_801028D4_jp;
void func_80060154_jp(Game_Play*, f32*, s_xyz*);
void Camera2_main_Simple_AngleDistStd(Game_Play* play, s_xyz* angle, f32* dist) {
    *angle = D_801028D4_jp;
    *dist = 620.0f;
    if (func_8005F4E4_jp() == FALSE && (CAMERA(play)->flags & 1) == 0) {
        func_80060154_jp(play, dist, angle);
    }
}

/* GameCube Camera2_Simple_MorphDistance. */
void func_80063B1C_jp(Game_Play* play, f32 distance, s32 step) {
    NativeCamera2* camera = CAMERA(play);
    f32* current = &camera->focusDistance;
    f32* velocity = &camera->focusDistanceVelocity;
    f32 previous = *current;

    inter_float(current, distance, step);
    if (step == 0) {
        *velocity = 0.0f;
    } else {
        *velocity = *current - previous;
    }
}



void func_80063B8C_jp(Game_Play* play, const s_xyz* goal,
                     s32 morphCounter) {
    NativeCamera2* camera = CAMERA(play);
    s_xyz* angle = &camera->direction;
    s_xyz* velocity = &camera->directionVelocity;
    s_xyz last;
    f32 t;

    if (morphCounter == 0) {
        angle->x = goal->x;
        angle->y = goal->y;
        angle->z = goal->z;
        velocity->x = 0;
        velocity->y = 0;
        velocity->z = 0;
    } else {
        last = *angle;
        t = 1.0f / (f32)morphCounter;

        cKF_SkeletonInfo_subRotInterpolation(
            t, &angle->x, last.x, goal->x);
        cKF_SkeletonInfo_subRotInterpolation(
            t, &angle->y, last.y, goal->y);
        cKF_SkeletonInfo_subRotInterpolation(
            t, &angle->z, last.z, goal->z);

        velocity->z = angle->x - last.x;
        velocity->y = angle->y - last.y;
        velocity->z = angle->z - last.z;
    }
}


#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/683030/func_80063CA0_jp.s")

/* GameCube Camera2_Simple_AddCullTimer */
void func_80063D10_jp(Game_Play* play) {
    func_80060D1C_jp(&CAMERA(play)->mainData.simple.cullTimer, 3.0f);
}

/* GameCube Camera2_main_Simple */
void func_80063D38_jp(Game_Play* play) {
    func_80063CA0_jp(play);
    func_80060FDC_jp(play);
    func_80060DA8_jp(play);
    if (CAMERA(play)->mainData.simple.mode == 1) {
        func_80063D10_jp(play);
        Camera2_Talk_SetTalking_Cull(play);
    }
    func_80064F84_jp(play);
}

s32 Camera2_request_main_listen_front_low_talk(Game_Play* play, Actor* speaker, Actor* listener, s32 priority) {
    extern s32 func_80063E14_jp(Game_Play*, Actor*, Actor*, f32, s32, s16, s16, f32);
    s16 angle = sin_s(listener->world.rot.y) < 0.0f ? 0x7838 : -0x7838;
    return func_80063E14_jp(play, speaker, listener, 1.0f, priority, 1000, angle, 0.0f);
}

/* GameCube Camera2_request_main_cust_talk */
s32 func_80063E14_jp(Game_Play* play, Actor* speaker, Actor* listener, f32 centerRatio,
                    s32 priority, s16 angleX, s16 angleY, f32 distance) {
    if (func_80060554_jp(play, priority) > 0) {
        CAMERA(play)->requestData.custTalk.speaker = speaker;
        CAMERA(play)->requestData.custTalk.listener = listener;
        CAMERA(play)->requestData.custTalk.centerRatio = centerRatio;
        CAMERA(play)->requestData.custTalk.angleX = angleX;
        CAMERA(play)->requestData.custTalk.angleY = angleY;
        CAMERA(play)->requestData.custTalk.distance = distance;
        func_80060574_jp(play, CAMERA2_PROCESS_CUST_TALK, priority);
        return TRUE;
    }
    return FALSE;
}

/* GameCube Camera2_setup_main_Cust_talk */
void func_80063E94_jp(Game_Play* play) {
    CAMERA(play)->mainData.custTalk.speaker = CAMERA(play)->requestData.custTalk.speaker;
    CAMERA(play)->mainData.custTalk.listener = CAMERA(play)->requestData.custTalk.listener;
    CAMERA(play)->mainData.custTalk.centerRatio = CAMERA(play)->requestData.custTalk.centerRatio;
    CAMERA(play)->mainData.custTalk.angleX = CAMERA(play)->requestData.custTalk.angleX;
    CAMERA(play)->mainData.custTalk.angleY = CAMERA(play)->requestData.custTalk.angleY;
    CAMERA(play)->mainData.custTalk.distance = CAMERA(play)->requestData.custTalk.distance;
    CAMERA(play)->mainData.custTalk.cullTimer = 0.0f;
    func_8006052C_jp(play);
    CAMERA(play)->requestedMainIndexPriority = 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/683030/func_80063EF0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/683030/func_80063F9C_jp.s")

void func_80063EF0_jp(Game_Play*, Actor*, Actor*, f32, f32);
void func_80063F9C_jp(Game_Play*, Actor*, Actor*, f32, s_xyz*);
void func_80064028_jp(Game_Play* play) {
    CameraMainData* data = &CAMERA(play)->mainData;
    Actor* speaker = data->custTalk.speaker;
    Actor* listener = data->custTalk.listener;

    if (speaker != NULL || listener != NULL) {
        f32 distance;
        s_xyz direction;
        f32 ratio = data->custTalk.centerRatio;

        if (speaker == NULL || listener == NULL) {
            distance = 0.0f;
        } else {
            distance = search_position_distance(
                &speaker->world.pos, &listener->world.pos);
        }

        func_80063EF0_jp(play, speaker, listener,
                          distance, ratio);

        func_80063F9C_jp(play, speaker, listener,
                          distance, &direction);

        func_8005F814_jp(play, &direction, FALSE);
        func_8005F6E0_jp(play);
        func_8005F9B4_jp(play);
    }
}

/* GameCube Camera2_Cust_Talk_AddCullTimer */
void func_800640FC_jp(Game_Play* play) {
    func_80060D1C_jp(&CAMERA(play)->mainData.custTalk.cullTimer, 7.5f);
}

/* GameCube Camera2_main_Cust_talk */
void func_80064124_jp(Game_Play* play) {
    func_80064028_jp(play);
    func_80060FDC_jp(play);
    func_80060DA8_jp(play);
    func_800640FC_jp(play);
    Camera2_Talk_SetTalking_Cull(play);
    func_80064F84_jp(play);
}

/* GameCube Camera2_request_BuySikimono_WallPaper; native 14-step morph. */
s32 func_80064178_jp(Game_Play* play, xyz_t* center, xyz_t* eye) {
    return func_800641F8_jp(play, center, eye, center, eye, 0.6f, 0.3f, 1, 14, 5);
}

/* GameCube Camera2_Inter_set_reverse_mode (native has one Inter mode). */
s32 func_800641CC_jp(Game_Play* play) {
    NativeCamera2* camera = CAMERA(play);
    if (CAMERA(play)->nowMainIndex == CAMERA2_PROCESS_INTER) {
        camera->mainData.inter.flags |= 2;
    }
    return TRUE;
}

/* GameCube Camera2_request_main_inter */
s32 func_800641F8_jp(Game_Play* play, const xyz_t* startCenter, const xyz_t* startEye,
                    const xyz_t* goalCenter, const xyz_t* goalEye, f32 slope0,
                    f32 slope1, u32 flags, s32 morphCounter, s32 priority) {
    if (func_80060554_jp(play, priority) > 0) {
        CAMERA(play)->requestData.inter.startingCenterPos = *startCenter;
        CAMERA(play)->requestData.inter.startingEyePos = *startEye;
        CAMERA(play)->requestData.inter.goalCenterPos = *goalCenter;
        CAMERA(play)->requestData.inter.goalEyePos = *goalEye;
        CAMERA(play)->requestData.inter.slope0 = slope0;
        CAMERA(play)->requestData.inter.slope1 = slope1;
        CAMERA(play)->requestData.inter.flags = flags;
        CAMERA(play)->requestData.inter.morphCounter = morphCounter;
        func_80060574_jp(play, CAMERA2_PROCESS_INTER, priority);
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/683030/func_800642D8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/683030/func_800643D4_jp.s")

/* Inter mode, interpolate eye position. */
void func_80064444_jp(Game_Play* play, f32 t) {
    Math3DInDivPos2(&CAMERA(play)->mainData.inter.startingEyePos,
                   &CAMERA(play)->mainData.inter.goalEyePos, t, &CAMERA(play)->eye);
}

void func_8006447C_jp(Game_Play* play) {
    NativeCamera2* camera = CAMERA(play);

    if (camera->mainData.inter.flags & 2) {
        if (camera->mainData.inter.nowDelta <= 0) {
            camera->mainData.inter.nowDelta = 0;
            Camera2_request_main_normal(play, 0, 5);
        } else {
            camera->mainData.inter.nowDelta--;
        }
    } else {
        if (camera->mainData.inter.nowDelta >=
            camera->mainData.inter.maxDelta) {
            camera->mainData.inter.nowDelta =
                camera->mainData.inter.maxDelta;
        } else {
            camera->mainData.inter.nowDelta++;
        }
    }
}

void func_800643D4_jp(Game_Play*, f32);
void func_8005F3DC_jp(Game_Play*);
void func_800644FC_jp(Game_Play* play) {
    f32 t;
    CameraMainData* data = &CAMERA(play)->mainData;
    s32 now = data->inter.nowDelta;
    s32 max = data->inter.maxDelta;
    f32 slope0 = data->inter.slope0;
    f32 slope1 = data->inter.slope1;

    if (max != 0) {
        t = cKF_HermitCalc((f32)now / max, 1.0f,
                           0.0f, 1.0f, slope0, slope1);
    } else {
        t = 0.0f;
    }

    func_800643D4_jp(play, t);
    func_80064444_jp(play, t);
    func_8006447C_jp(play);
    func_8005F3DC_jp(play);
    func_8005F9B4_jp(play);
}

/* GameCube Camera2_main_Inter */
void func_800645B0_jp(Game_Play* play) {
    func_800644FC_jp(play);
    func_80060FDC_jp(play);
    func_80060DA8_jp(play);
    func_80064F84_jp(play);
}

/* GameCube Camera2_request_main_staff_roll */
s32 func_800645EC_jp(Game_Play* play, Actor* speaker, Actor* listener, s32 priority) {
    if (func_80060554_jp(play, priority) > 0) {
        CAMERA(play)->requestData.staffRoll.speaker = speaker;
        CAMERA(play)->requestData.staffRoll.listener = listener;
        func_80060574_jp(play, CAMERA2_PROCESS_STAFF_ROLL, priority);
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/683030/func_8006464C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/683030/func_800646FC_jp.s")

typedef struct CameraStaffNative {
    u8 unk_00[0x24];
    s16 rotationYDelta;
    s16 radiusDelta;
    s16 rotationXDelta;
    u8 unk_2A[0xA];
    s16 lastDirectionY;
} CameraStaffNative;

#define Camera2_Staff_Roll_DistAngle func_800649BC_jp

void Camera2_Staff_Roll_DistAngle(Game_Play* play, Actor* speaker UNUSED,
                      Actor* listener UNUSED, f32 distance UNUSED,
                      s_xyz* angle) {
    CameraStaffNative* staff =
        (CameraStaffNative*)&CAMERA(play)->mainData;
    s16 temp;
    f32 dist;

    temp = ((f32)staff->radiusDelta / 2300.0f) * 65535.0f;
    dist = ((sin_s(temp) * 0.2f + 1.0f) - 0.2f) * 575.0f;

    temp = ((f32)staff->rotationXDelta / 2000.0f) * 65536.0f;
    angle->x = (s16)(sin_s(temp) * 5000.0f);

    angle->y =
        (s16)((-(f32)staff->rotationYDelta / 1300.0f)
              * 65535.0f) +
        staff->lastDirectionY + 0x8000;

    angle->z = 0;
    func_8005FF3C_jp(play, dist, FALSE);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/683030/func_80064B20_jp.s")

/* GameCube Camera2_main_Staff_roll */
void func_80064EA0_jp(Game_Play* play) {
    func_80064B20_jp(play);
    func_80060FDC_jp(play);
    func_80060DA8_jp(play);
    func_80064F84_jp(play);
}

void func_80064EDC_jp(Game_Play* play) {
    CAMERA(play)->flags |= 1;
}

void func_80064EF0_jp(Game_Play* play) {
    CAMERA(play)->flags &= ~1U;
}

void func_80064F08_jp(Game_Play* play, xyz_t* offset) {
    CAMERA(play)->offsetEye = *offset;
}

void func_80064F28_jp(Game_Play* play, xyz_t* offset) {
    CAMERA(play)->offsetCenter = *offset;
}

/* GameCube Init_Camera2 */
void func_80064F48_jp(Game_Play* play) {
    play->camera = D_801028E0_jp;
}

/* GameCube Camera2_change_main_index */
void func_80064F84_jp(Game_Play* play) {
    if (CAMERA(play)->requestedMainIndexFlag) {
        s32 idx = CAMERA(play)->requestedMainIndex;
        if (idx >= 0 && idx < CAMERA2_PROCESS_NUM) {
            CameraModeCallback callback = D_80102A18_jp[idx];
            if (callback != NULL) {
                callback(play);
            }
        }
    }
}

void Camera2_process(Game_Play* play) {
    s32 idx = CAMERA(play)->nowMainIndex;
    if (idx >= 0 && idx < CAMERA2_PROCESS_NUM) {
        CameraModeCallback callback = D_80102A48_jp[idx];
        if (callback != NULL) {
            callback(play);
            func_80060FE8_jp(play);
        }
    }
}

void Camera2_draw(Game_Play* play) {
}
