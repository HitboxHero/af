#ifndef AC_NPC_H
#define AC_NPC_H

#include "ultra64.h"
#include "m_actor.h"
#include "m_collision_obj.h"
#include "unk.h"

struct Game_Play;
struct Npc;
struct NpsSchedule;

typedef void (*NpcActionFunc)(struct Npc*, struct Game_Play*);

typedef struct NpcActorInfo {
    /* 0x0 */ struct Animal_c* animal;
    /* 0x4 */ struct NpcList* list;
} NpcActorInfo; // size = 0x8

typedef struct Npc {
    /* 0x000 */ Actor actor;
    /* 0x174 */ NpcActorInfo npcInfo;
    /* 0x17C */ struct NpsSchedule* schedule;
    /* 0x180 */ UNK_TYPE1 unk_180[8];
    /* 0x188 */ s32 mainAnimationState;
    /* 0x18C */ UNK_TYPE1 unk_18C[0x57C];
    /* 0x708 */ s32 unk_708;
    /* 0x70C */ UNK_TYPE1 unk_70C[0x1D];
    /* 0x729 */ u8 subAnimType;
    /* 0x72A */ UNK_TYPE1 unk_72A[1];
    /* 0x72B */ u8 unk_72B;
    /* 0x72C */ UNK_TYPE1 unk_72C[0x6C];
    /* 0x798 */ s32 thinkIndex;
    /* 0x79C */ u8 thinkEnd;
    /* 0x79D */ u8 forceCallFlag;
    /* 0x79E */ u16 forceCallTimer;
    /* 0x7A0 */ UNK_TYPE1 unk_7A0[8];
    /* 0x7A8 */ u32 thinkInterruptFlags;
    /* 0x7AC */ u8 scheduleType;
    /* 0x7AD */ u8 scheduleStep;
    /* 0x7AE */ UNK_TYPE1 unk_7AE[0x16];
    /* 0x7C4 */ u8 unk_7C4;
    /* 0x7C5 */ u8 actionIndex;
    /* 0x7C6 */ u8 actionStep;
    /* 0x7C7 */ u8 actionType;
    /* 0x7C8 */ u8 actionFeel;
    /* 0x7C9 */ u8 actionObject;
    /* 0x7CA */ u16 actionObjectId;
    /* 0x7CC */ s16 actionMoveX;
    /* 0x7CE */ s16 actionMoveZ;
    /* 0x7D0 */ UNK_TYPE1 unk_7D0[8];
    /* 0x7D8 */ u16 requestActArgs[6];
    /* 0x7E4 */ u8 requestUmbFlag;
    /* 0x7E5 */ UNK_TYPE1 unk_7E5[0x17];
    /* 0x7FC */ u8 hideFlag;
    /* 0x7FD */ u8 hideRequest;
    /* 0x7FE */ u8 conditionAction;
    /* 0x7FF */ u8 talkCondition;
    /* 0x800 */ u8 unk_800;
    /* 0x801 */ u8 entranceFlag;
    /* 0x802 */ u16 fatigue;
    /* 0x804 */ UNK_TYPE1 unk_804[8];
    /* 0x80C */ u32 demoFlags;
    /* 0x810 */ u32 talkDemoFlagsSave;
    /* 0x814 */ UNK_TYPE1 unk_814[4];
    /* 0x818 */ u8 appearFlag;
    /* 0x819 */ u8 appearRotation;
    /* 0x81A */ UNK_TYPE1 unk_81A[0x44];
    /* 0x85E */ u8 umbrellaDisabled;
    /* 0x85F */ UNK_TYPE1 unk_85F[0x49];
    /* 0x8A8 */ struct Npc* palActor;
    /* 0x8AC */ s32 palActorIgnoreTimer;
    /* 0x8B0 */ UNK_TYPE1 unk_8B0[0xC];
    /* 0x8BC */ f32 dstPosX;
    /* 0x8C0 */ f32 dstPosZ;
    /* 0x8C4 */ f32 avoidPosX;
    /* 0x8C8 */ f32 avoidPosZ;
    /* 0x8CC */ s16 moveTimer;
    /* 0x8CE */ u8 avoidDirection;
    /* 0x8CF */ u8 rangeType;
    /* 0x8D0 */ UNK_TYPE1 unk_8D0[0xC];
    /* 0x8DC */ s16 movementAngle;
    /* 0x8DE */ s16 movementAngleAdd;
    /* 0x8E0 */ f32 arrivalAreaRadius;
    /* 0x8E4 */ UNK_TYPE1 unk_8E4[9];
    /* 0x8ED */ u8 demoMoveTimer;
    /* 0x8EE */ UNK_TYPE1 unk_8EE[2];
    /* 0x8F0 */ ClObjPipe collider;
    /* 0x90C */ UNK_TYPE1 unk_90C[0x1F];
    /* 0x92B */ u8 talkTurn;
    /* 0x92C */ s16 talkDefaultAnimation;
    /* 0x92E */ UNK_TYPE1 unk_92E[0xE];
} Npc; // size = 0x93C

#endif
