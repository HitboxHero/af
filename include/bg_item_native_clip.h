#ifndef BG_ITEM_NATIVE_CLIP_H
#define BG_ITEM_NATIVE_CLIP_H

#include "bg_item_common.h"

struct ShadowData;

/* Native seasonal clip, including callbacks absent from the incomplete shared header. */
typedef struct NativeSeasonClip {
    BgItemCommonData* common;
    void (*shadow)(struct Game_Play*, struct ShadowData*, s32);
    void (*singleDraw)(struct Game_Play*, u16, xyz_t*, f32,
                       s32, s32, s32);
    s32 (*cutCount)(struct Game_Play*, s32, s32);
    s32 (*dig)(u16, xyz_t*, u16, u16);
    s32 (*bury)(u16, xyz_t*, u16);
    s32 (*pitFall)(u16, s32, s32, u16);
    s32 (*pitStop)(u16, s32, s32, u16);
    s32 (*pitExit)(u16, s32, s32, u16);
    void* unk_24;
    s32 (*randPos)(xyz_t*, xyz_t*);
    s32 (*coin)(xyz_t*, s16);
    s32 (*fruitSet)(u16, void*, xyz_t*, s16);
    void (*fly)(u16, xyz_t*, s16);
    void (*fruitDrop)(u16, s32, s32, xyz_t*);
    s32 (*playerDrop)(struct Game_Play*, u16, s32, s32);
    s32 (*dropV1)(u16, xyz_t*, xyz_t*);
    BgItemHoleEffect* hole;
    BgItemActionEntry* drop;
    Actor* actor;
    s32 (*fade)(u16, xyz_t*);
} NativeSeasonClip;

typedef char NativeSeasonClipSizeCheck[
    sizeof(NativeSeasonClip) == 0x54 ? 1 : -1
];

typedef char NativeSeasonClipDropCheck[
    offsetof(NativeSeasonClip, drop) == 0x48 ? 1 : -1
];
typedef char NativeSeasonClipCutCheck[(offsetof(NativeSeasonClip, cutCount) == 0xC) ? 1 : -1];
typedef char NativeSeasonClipFruitCheck[(offsetof(NativeSeasonClip, fruitDrop) == 0x38) ? 1 : -1];

#endif
