#ifndef AC_QUEST_MANAGER_H
#define AC_QUEST_MANAGER_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"
#include "m_quest.h"
#include "m_submenu.h"

struct Game_Play;
struct Quest_Manager;
struct Animal_c;
struct Anmmem_c;

typedef void (*Quest_ManagerActionFunc)(struct Quest_Manager*, struct Game_Play*);

typedef struct QuestRegistration {
    /* 0x00 */ void (*checkLimit)(struct Quest_Manager*, struct QuestRegistration*);
    /* 0x04 */ s32 (*checkFinish)(QuestBase*, struct Animal_c*);
    /* 0x08 */ QuestBase* questInfo;
    /* 0x0C */ PersonalID_c* player;
    /* 0x10 */ AnmPersonalID_c fromId;
    /* 0x1C */ AnmPersonalID_c toId;
    /* 0x28 */ u16 item;
    /* 0x2A */ u8 unk2A[2];
    /* 0x2C */ s32 animalIdx;
} QuestRegistration; // size = 0x30

typedef struct QuestSetData {
    /* 0x00 */ u8 unk00[0x14];
    /* 0x14 */ s32 messageStart[13];
} QuestSetData; // size = 0x48

typedef struct QuestFlowerWork {
    s32 goal;
    s32 existing;
    s32 remaining;
} QuestFlowerWork;

typedef struct QuestTarget {
    /* 0x00 */ QuestBase questInfo;
    /* 0x0C */ AnmPersonalID_c* fromId;
    /* 0x10 */ AnmPersonalID_c* toId;
    /* 0x14 */ s32 itemIdx;
    /* 0x18 */ u16 item;
    /* 0x1A */ u8 unk1A[2];
    /* 0x1C */ s32 rewardKind;
    /* 0x20 */ u16 reward;
    /* 0x22 */ u8 unk22[2];
    /* 0x24 */ s32 pay;
    /* 0x28 */ lbRTC_time_c limit;
    /* 0x30 */ QuestSetData* setData;
    /* 0x34 */ s32 freeDataIdx;
    /* 0x38 */ void* freeData;
    /* 0x3C */ s8 errandType;
    /* 0x3D */ u8 unk3D[3];
    /* 0x40 */ QuestFlowerWork work;
} QuestTarget; // size = 0x4C

typedef struct QuestChoice {
    s32 ids[4];
    s32 count;
    s32 action;
} QuestChoice; // size = 0x18

typedef struct Quest_Manager {
    /* 0x000 */ Actor actor;
    /* 0x174 */ Submenu* submenu;
    /* 0x178 */ Actor** client;
    /* 0x17C */ struct Anmmem_c** memory;
    /* 0x180 */ u8* mode;
    /* 0x184 */ u8 talkState, subTalkState, talkStep, unk187;
    /* 0x188 */ QuestChoice choice;
    /* 0x1A0 */ s32 message, categoryStart, category;
    /* 0x1AC */ u16 order[2];
    /* 0x1B0 */ s32 waitFlags[3];
    /* 0x1BC */ u16 handoverItem;
    /* 0x1BE */ u8 unk1BE[2];
    /* 0x1C0 */ QuestTarget target;
    /* 0x20C */ QuestRegistration registrations[35];
    /* 0x89C */ s32 registIdx, registCount;
    /* 0x8A4 */ u8 unk8A4[0xC];
    /* 0x8B0 */ void* overlay;
    /* 0x8B4 */ s32 (*talkInit)(struct Quest_Manager*);
    /* 0x8B8 */ s32 (*talkCommon)(struct Quest_Manager*, s32);
    /* 0x8BC */ void (*clearRegist)(QuestRegistration*, s32);
    /* 0x8C0 */ void (*registerQuest)(struct Quest_Manager*, s32*, QuestBase*, s32);
    /* 0x8C4 */ s32 (*getTimeKind)(s32);
    /* 0x8C8 */ u16 cloth;
    /* 0x8CA */ u8 talkType, talkChangeType;
    /* 0x8CC */ u8 unk8CC[0xC];
} Quest_Manager; // size = 0x8D8

#endif
