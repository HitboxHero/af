#ifndef AC_GYOEI_H
#define AC_GYOEI_H

#include "ultra64.h"
#include "m_actor.h"
#include "m_collision_obj.h"
#include "unk.h"

struct Game_Play;
struct Gyoei;
struct Uki;
struct GyoeiCtrl;
typedef void (*GyoeiCtrlMoveProc)(struct GyoeiCtrl*, struct Game_Play*);

typedef void (*GyoeiActionFunc)(struct Gyoei*, struct Game_Play*);

typedef struct GyoeiCtrl {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x54];
    /* 0x1C8 */ struct Uki* uki;
    /* 0x1CC */ s32 exist;
    /* 0x1D0 */ s32 draw_type;
    /* 0x1D4 */ s32 fish_type;
    /* 0x1D8 */ s16 size;
    /* 0x1DA */ u8 unk_1DA[2];
    /* 0x1DC */ s32 action;
    /* 0x1E0 */ GyoeiCtrlMoveProc move;
    /* 0x1E4 */ s32 animeFrame;
    /* 0x1E8 */ f32 acceleration;
    /* 0x1EC */ f32 target_speed;
    /* 0x1F0 */ f32 radius;
    /* 0x1F4 */ u8* segment;
    /* 0x1F8 */ ClObjPipe collider;
    /* 0x214 */ s32 countdown;
    /* 0x218 */ u8 unk_218[0xC];
    /* 0x224 */ f32 phase;
    /* 0x228 */ s16 work228;
    /* 0x22A */ s16 timer;
    /* 0x22C */ s16 swork2;
    /* 0x22E */ s16 targetYaw;
    /* 0x230 */ s16 swork4;
    /* 0x232 */ s16 move_counter;
    /* 0x234 */ s16 move_angle;
    /* 0x236 */ s16 pattern_subcounter;
    /* 0x238 */ s16 pattern_counter;
    /* 0x23A */ s16 work23A;
    /* 0x23C */ u16 fish_flags;
    /* 0x23E */ u8 swimMode;
    /* 0x23F */ u8 escape_flag;
    /* 0x240 */ u8 unk_240[4];
    /* 0x244 */ u8* overlay;
} GyoeiCtrl; // size = 0x248

typedef struct Gyoei {
    /* 0x000 */ Actor actor;
    /* 0x174 */ GyoeiCtrl ctrl[2];
    /* 0x604 */ s32 keep_bank;
    /* 0x608 */ u8 exist[4];
    /* 0x60C */ s32 segment_type[4];
    /* 0x61C */ u8* segment[4];
    /* 0x62C */ u8* keep_segment[4];
} Gyoei; // size = 0x63C

#endif
