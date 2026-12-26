#ifndef AC_HALLOWEEN_NPC_H
#define AC_HALLOWEEN_NPC_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct Halloween_Npc;

typedef void (*Halloween_NpcActionFunc)(struct Halloween_Npc*, struct Game_Play*);

typedef struct Halloween_Npc {
    /* 0x000 */ Actor actor;
    /* 0x174 */ struct Animal_c* animal;
    /* 0x178 */ u8 unk_178[0x8];
    /* 0x180 */ struct HalloweenTalkInfo* talk_info;
    /* 0x184 */ u8 unk_184[0x618];
    /* 0x79C */ u8 talk_done;
    /* 0x79D */ u8 unk_79D[0x7];
    /* 0x7A4 */ void (*think_proc)(Actor*, struct Game_Play*, s32);
    /* 0x7A8 */ s32 interrupt_flags;
    /* 0x7AC */ u8 unk_7AC[0x1];
    /* 0x7AD */ u8 think_index;
    /* 0x7AE */ u8 unk_7AE[0x12];
    /* 0x7C0 */ void (*schedule_proc)(Actor*, struct Game_Play*, s32);
    /* 0x7C4 */ u8 unk_7C4[0x1];
    /* 0x7C5 */ u8 act_index;
    /* 0x7C6 */ u8 step;
    /* 0x7C7 */ u8 unk_7C7[0x2];
    /* 0x7C9 */ u8 act_obj;
    /* 0x7CA */ u8 unk_7CA[0x6];
    /* 0x7D0 */ void (*act_proc)(Actor*, struct Game_Play*, s32);
    /* 0x7D4 */ u8 act_priority;
    /* 0x7D5 */ u8 act_idx;
    /* 0x7D6 */ u8 act_type;
    /* 0x7D7 */ u8 unk_7D7;
    /* 0x7D8 */ u8 request_args[12];
    /* 0x7E4 */ u8 unk_7E4[0x19];
    /* 0x7FD */ u8 hide_request;
    /* 0x7FE */ u8 unk_7FE[0xE];
    /* 0x80C */ s32 demo_flg;
    /* 0x810 */ u8 unk_810[0x9C];
    /* 0x8AC */ s32 palActorIgnoreTimer;
    /* 0x8B0 */ u8 unk_8B0[0x61];
    /* 0x911 */ u8 check_kind;
    /* 0x912 */ u8 unk_912[0xA];
    /* 0x91C */ ActorFunc talk_request;
    /* 0x920 */ u8 unk_920[0x18];
    /* 0x938 */ s32 action;
    /* 0x93C */ void (*action_proc)(struct Halloween_Npc*, struct Game_Play*);
    /* 0x940 */ s32 talk_range;
    /* 0x944 */ void (*talk_proc)(struct Halloween_Npc*, struct Game_Play*);
    /* 0x948 */ u16 received_item;
    /* 0x94A */ u8 unk_94A[0x2];
    /* 0x94C */ s32 waiting;
} Halloween_Npc; // size = 0x950

#endif
