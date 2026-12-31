#ifndef AC_NPC_H
#define AC_NPC_H

#include "ultra64.h"
#include "m_actor.h"
#include "m_collision_obj.h"
#include "unk.h"
#include "m_npc_schedule.h"

struct Game_Play;
struct Npc;
struct NpsSchedule;

typedef void (*NpcActionFunc)(struct Npc*, struct Game_Play*);
typedef void (*NpcDispatchFunc)(struct Npc*, struct Game_Play*, s32);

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
    /* 0x18C */ UNK_TYPE1 unk_18C[0x2C];
    /* 0x1B8 */ f32 mainMorphCounter;
    /* 0x1BC */ UNK_TYPE1 unk_1BC[0x1B8];
    /* 0x374 */ f32 subMorphCounter;
    /* 0x378 */ UNK_TYPE1 unk_378[0x1B8];
    /* 0x530 */ f32 blendMorphCounter;
    /* 0x534 */ UNK_TYPE1 unk_534[0x1D4];
    /* 0x708 */ s32 unk_708;
    /* 0x70C */ UNK_TYPE1 unk_70C[0x19];
    /* 0x725 */ u8 clothChangeStep;
    /* 0x726 */ u16 requestedCloth;
    /* 0x728 */ s8 clothBankIndex;
    /* 0x729 */ u8 subAnimType;
    /* 0x72A */ UNK_TYPE1 unk_72A[1];
    /* 0x72B */ u8 unk_72B;
    /* 0x72C */ UNK_TYPE1 unk_72C[0x6C];
    /* 0x798 */ s32 thinkIndex;
    /* 0x79C */ u8 thinkEnd;
    /* 0x79D */ u8 forceCallFlag;
    /* 0x79E */ u16 forceCallTimer;
    /* 0x7A0 */ s32 forceCallMessage;
    /* 0x7A4 */ NpcDispatchFunc specialThinkProc;
    /* 0x7A8 */ u32 thinkInterruptFlags;
    /* 0x7AC */ u8 scheduleType;
    /* 0x7AD */ u8 scheduleStep;
    /* 0x7AE */ UNK_TYPE1 unk_7AE[2];
    /* 0x7B0 */ NpsSchedule localSchedule;
    /* 0x7C0 */ NpcDispatchFunc specialScheduleProc;
    /* 0x7C4 */ u8 actionPriority;
    /* 0x7C5 */ u8 actionIndex;
    /* 0x7C6 */ u8 actionStep;
    /* 0x7C7 */ u8 actionType;
    /* 0x7C8 */ u8 actionFeel;
    /* 0x7C9 */ u8 actionObject;
    /* 0x7CA */ u16 actionObjectId;
    /* 0x7CC */ s16 actionMoveX;
    /* 0x7CE */ s16 actionMoveZ;
    /* 0x7D0 */ NpcDispatchFunc specialActionProc;
    /* 0x7D4 */ u8 requestActPriority;
    /* 0x7D5 */ u8 requestActIndex;
    /* 0x7D6 */ u8 requestActType;
    /* 0x7D7 */ UNK_TYPE1 unk_7D7[1];
    /* 0x7D8 */ u16 requestActArgs[6];
    /* 0x7E4 */ u8 requestUmbFlag;
    /* 0x7E5 */ UNK_TYPE1 unk_7E5;
    /* 0x7E6 */ u8 requestEventType;
    /* 0x7E7 */ u8 requestEventPriority;
    /* 0x7E8 */ u32 requestEventData;
    /* 0x7EC */ xyz_t requestEventPos;
    /* 0x7F8 */ UNK_TYPE1 unk_7F8[4];
    /* 0x7FC */ u8 hideFlag;
    /* 0x7FD */ u8 hideRequest;
    /* 0x7FE */ u8 conditionAction;
    /* 0x7FF */ u8 talkCondition;
    /* 0x800 */ u8 greetingFlag;
    /* 0x801 */ u8 entranceFlag;
    /* 0x802 */ u16 fatigue;
    /* 0x804 */ s32 feelTimer;
    /* 0x808 */ UNK_TYPE1 unk_808[4];
    /* 0x80C */ u32 demoFlags;
    /* 0x810 */ u32 talkDemoFlagsSave;
    /* 0x814 */ u32 greetingDemoFlagsSave;
    /* 0x818 */ u8 appearFlag;
    /* 0x819 */ u8 appearRotation;
    /* 0x81A */ u8 pitfallFlag;
    /* 0x81B */ UNK_TYPE1 unk_81B;
    /* 0x81C */ u32 actorStateSave;
    /* 0x820 */ Actor* nearestNpc;
    /* 0x824 */ Actor* nearestMale;
    /* 0x828 */ Actor* nearestNonMale;
    /* 0x82C */ s8* friendship;
    /* 0x830 */ s32 overFriendship;
    /* 0x834 */ u16* underFg;
    /* 0x838 */ s32 utX;
    /* 0x83C */ s32 utZ;
    /* 0x840 */ u8 leftHandType;
    /* 0x841 */ u8 leftHandRequestType;
    /* 0x842 */ u16 leftHandItem;
    /* 0x844 */ u8 leftHandAfterMode;
    /* 0x845 */ u8 leftHandPresent;
    /* 0x846 */ UNK_TYPE1 unk_846[2];
    /* 0x848 */ Actor* leftHandActor;
    /* 0x84C */ UNK_TYPE1 unk_84C[0xC];
    /* 0x858 */ u8 rightHandItemType;
    /* 0x859 */ u8 rightHandRequestType;
    /* 0x85A */ UNK_TYPE1 unk_85A[4];
    /* 0x85E */ u8 umbrellaDisabled;
    /* 0x85F */ UNK_TYPE1 unk_85F[1];
    /* 0x860 */ Actor* rightHandActor;
    /* 0x864 */ UNK_TYPE1 unk_864[0x3C];
    /* 0x8A0 */ ActorFunc moveProc;
    /* 0x8A4 */ ActorFunc drawProc;
    /* 0x8A8 */ Actor* palActor;
    /* 0x8AC */ s32 palActorIgnoreTimer;
    /* 0x8B0 */ f32 maxSpeed;
    /* 0x8B4 */ f32 acceleration;
    /* 0x8B8 */ f32 deceleration;
    /* 0x8BC */ f32 dstPosX;
    /* 0x8C0 */ f32 dstPosZ;
    /* 0x8C4 */ f32 avoidPosX;
    /* 0x8C8 */ f32 avoidPosZ;
    /* 0x8CC */ s16 moveTimer;
    /* 0x8CE */ u8 avoidDirection;
    /* 0x8CF */ u8 rangeType;
    /* 0x8D0 */ f32 rangeCenterX;
    /* 0x8D4 */ f32 rangeCenterZ;
    /* 0x8D8 */ f32 rangeRadius;
    /* 0x8DC */ s16 movementAngle;
    /* 0x8DE */ s16 movementAngleAdd;
    /* 0x8E0 */ f32 arrivalAreaRadius;
    /* 0x8E4 */ Actor* movementTarget;
    /* 0x8E8 */ UNK_TYPE1 unk_8E8[2];
    /* 0x8EA */ s16 bodyAngle;
    /* 0x8EC */ u8 overrideBodyAngle;
    /* 0x8ED */ u8 demoMoveTimer;
    /* 0x8EE */ UNK_TYPE1 unk_8EE[2];
    /* 0x8F0 */ ClObjPipe collider;
    /* 0x90C */ f32 bgCheckRadius;
    /* 0x910 */ u8 collisionFlags;
    /* 0x911 */ u8 collisionCheckKind;
    /* 0x912 */ u8 collisionTurnFlag;
    /* 0x913 */ u8 unk_913[3];
    /* 0x916 */ s16 collisionTurnAngle;
    /* 0x918 */ u8 unk_918[4];
    /* 0x91C */ ActorFunc talkRequestProc;
    /* 0x920 */ s32 (*talkInitProc)(Actor*, struct Game_Play*);
    /* 0x924 */ s32 (*talkEndCheckProc)(Actor*, struct Game_Play*);
    /* 0x928 */ UNK_TYPE1 unk_928[2];
    /* 0x92A */ u8 demoCode;
    /* 0x92B */ u8 talkTurn;
    /* 0x92C */ s16 talkDefaultAnimation;
    /* 0x92E */ UNK_TYPE1 unk_92E[6];
    /* 0x934 */ u8 talkFeel;
    /* 0x935 */ u8 talkMemory;
    /* 0x936 */ UNK_TYPE1 unk_936[6];
} Npc; // size = 0x93C

#endif
