#include "overlays/actors/player_actor/m_player.h"
#include "m_player_lib.h"
#include "m_field_item_table.h"
#include "code_variables.h"
#include "m_common_data.h"
#include "unknown_structs.h"
#include "bg_police_item.h"
#include "m_lib.h"
#include "gfx.h"
#include "m_rcp.h"
#include "sys_matrix.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "m_name_table.h"
#define bPI_outPutData func_808EB720_jp
#define bPI_draw_item_loop func_808EBB4C_jp

void bPI_actor_move(Actor* thisx, Game_Play* game_play);
void bPI_actor_draw(Actor* thisx, Game_Play* game_play);
void func_808EB854_jp(BgPoliceDrawTable* table, BgPoliceBlock* block, u16* starts);
void func_808EB954_jp(BgPoliceItem* this, BgPoliceDrawTable* table, BgPoliceBlock* block);
void bPI_draw_item_loop(void);
void func_808EBC7C_jp(void);

extern s32 func_8008B200_jp(void), func_8008B300_jp(void);
void func_808EBA8C_jp(BgPoliceItem*, Game_Play*);

#if 0
ActorProfile BgPoliceItem_Profile = {
    /* */ ACTOR_BG_POLICE_ITEM,
    /* */ ACTOR_PART_0,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0x0000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(BgPoliceItem),
    /* */ (void*)none_proc1,
    /* */ (void*)none_proc1,
    /* */ bPI_actor_move,
    /* */ bPI_actor_draw,
    /* */ NULL,
};
#endif

void bPI_outPutData(u16* starts, BgPoliceDrawPos** output,
                      u16* count, s32 type, BgPoliceBlock* block,
                      s32 idx) {
    extern f32 D_FLT_808EBE6C_jp[];
    xyz_t pos;

    if (type != 27) {
        pos.x = D_FLT_808EBE6C_jp[idx & 0xF] + block->x;
        pos.z = D_FLT_808EBE6C_jp[(idx & 0xF0) >> 4] + block->z;
        pos.y = mCoBG_GetBgY_OnlyCenter_FromWpos2(pos, 1.0f);

        Matrix_translate(pos.x, pos.y, pos.z, MTXMODE_NEW);
        Matrix_scale(0.01f, 0.01f, 0.01f, MTXMODE_APPLY);
        Matrix_get(&(*output)->matrix);

        (*output)->next = starts[type] - *count;
        starts[type] = *count;
        (*output)++;
        (*count)++;
    }
}


extern void bPI_outPutData(u16*, BgPoliceDrawPos**, u16*,
                             s32, BgPoliceBlock*, s32);

void func_808EB854_jp(BgPoliceDrawTable* table,
                      BgPoliceBlock* block, u16* starts) {
    BgPoliceDrawPos* output = table->positions + 1;
    u16* fg = block->items;
    u16 item;
    u16 count = 1;
    s32 i;

    Matrix_push();

    for (i = 0; i < 0x100; i++, fg++) {
        if (*fg >= 0xF10A && *fg < 0xF12A) {
            item = common_data.save.policeKeepItems[*fg - 0xF10A];

            if (item != 0) {
                bPI_outPutData(
                    starts, &output, &count,
                    mNT_get_itemTableNo(item) - 1, block, i);
            }
        }
    }

    Matrix_pull();
}

void func_808EB954_jp(BgPoliceItem* this, BgPoliceDrawTable* table, BgPoliceBlock* block) {
    BgPoliceDrawPos* pos = table->positions;
    u16 starts[26];
    s32 i;
    u16* dest;
    u16* src;

    for (i = 0; i < 26; i++) {
        starts[i] = 0;
    }
    for (i = -1; i < 256; i++) {
        (pos++)->next = 256;
    }
    func_808EB854_jp(table, block, starts);
    dest = table->startIndex;
    src = starts;
    for (i = 1; i < 27; i++) {
        *dest++ = *src++;
    }
    this->drawTable.drawFlag = 1;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgPoliceItem/bg_police_item/func_808EBA24_jp.s")

extern void func_808EBA24_jp(BgPoliceItem* item);

void func_808EBA8C_jp(BgPoliceItem* item, Game_Play* play) {
    Player* player = get_player_actor_withoutCheck(play);

    if (player != NULL) {
        func_8008B1A0_jp((mFIItemTable*)&item->blockCount,
                         player->actor.world.pos,
                         "../bg_police_item_move.c_inc", 182);
    }
    func_808EBA24_jp(item);
}

void bPI_actor_move(Actor* thisx, Game_Play* play) {
    if (func_8008B200_jp() == TRUE || func_8008B300_jp() == TRUE) {
        func_808EBA8C_jp((BgPoliceItem*)thisx, play);
    }
}

void bPI_draw_item_loop(void) {
    extern BgPoliceDrawWork B_808EBEE0_jp;
    BgPoliceDrawPos* pos =
        B_808EBEE0_jp.table->positions + B_808EBEE0_jp.startIndex;
    Gfx* model = B_808EBEE0_jp.model;

    OPEN_POLY_OPA_DISP(B_808EBEE0_jp.gfx);

    gSPDisplayList(__polyOpa++, B_808EBEE0_jp.material);

    for (; pos->next != 256; pos += pos->next) {
        Matrix_put(&pos->matrix);
        gDPPipeSync(__polyOpa++);
        gSPMatrix(__polyOpa++, _Matrix_to_Mtx_new(B_808EBEE0_jp.gfx),
                  G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        gSPDisplayList(__polyOpa++, model);
    }

    CLOSE_POLY_OPA_DISP(B_808EBEE0_jp.gfx);
}

void func_808EBC7C_jp(void) {
    extern BgPoliceDrawWork B_808EBEE0_jp;
    extern Gfx* D_808EBD94_jp[];
    extern Gfx* D_808EBE00_jp[];
    u16* starts = B_808EBEE0_jp.table->startIndex;
    s32 i;

    _texture_z_light_fog_prim(B_808EBEE0_jp.gfx);
    for (i = 1; i < 27; i++, starts++) {
        if (*starts != 0) {
            B_808EBEE0_jp.startIndex = *starts;
            B_808EBEE0_jp.material = D_808EBD94_jp[i];
            B_808EBEE0_jp.model = D_808EBE00_jp[i];
            bPI_draw_item_loop();
        }
    }
}

void bPI_actor_draw(Actor* thisx, Game_Play* game_play) {
    extern BgPoliceDrawWork B_808EBEE0_jp;
    extern BgPoliceDrawTable* B_808EBEE8_jp;
    BgPoliceItem* this = (BgPoliceItem*)thisx;

    B_808EBEE0_jp.game = game_play;
    B_808EBEE0_jp.gfx = game_play->state.gfxCtx;
    if (this->drawTable.drawFlag == 1) {
        B_808EBEE8_jp = &this->drawTable;
        func_808EBC7C_jp();
    }
}
