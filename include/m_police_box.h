#ifndef M_POLICE_BOX_H
#define M_POLICE_BOX_H

#include "ultra64.h"

struct Game;

/* Preserve the original N64 linker symbols. */
#define mPB_copy_itemBuf func_800B60E0_jp
#define mPB_get_keep_item_sum func_800B6170_jp
#define mPB_keep_all_item_in_block func_800B62B0_jp
#define mPB_force_set_keep_item func_800B66CC_jp

#define mPB_POLICE_BOX_ITEM_STORAGE_COUNT 20

void mPB_copy_itemBuf(u16* itemBuf);
s32 mPB_get_keep_item_sum(void);
void mPB_keep_item(u16 item);
void mPB_keep_all_item_in_block(s32 blockX, s32 blockZ);
void mPB_force_set_keep_item(void);
void mPB_police_box_init(struct Game* game);

#endif
