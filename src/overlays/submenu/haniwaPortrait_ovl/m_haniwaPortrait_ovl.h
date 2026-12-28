#ifndef haniwaPortrait_ovl_H
#define haniwaPortrait_ovl_H

#include "ultra64.h"
#include "unk.h"

#include "c_keyframe.h"
#include "PreRender.h"
#include "overlays/submenu/submenu_ovl/m_submenu_ovl.h"

struct Submenu;

typedef struct HaniwaPortraitOverlay {
    /* 0x00 */ SkeletonInfoR keyframe;
    /* 0x70 */ s_xyz keyframeWork[8];
    /* 0xA0 */ s_xyz keyframeMorph[8];
    /* 0xD0 */ PreRender render;
    /* 0x120 */ void (*draw)(Submenu*, struct_8085E9B0_unk_10088*, struct GraphicsContext*, struct Game_Play*, f32, f32);
    /* 0x124 */ void (*move)(Submenu*);
    /* 0x128 */ u8 unk_128[8];
} HaniwaPortraitOverlay;

void mHP_haniwaPortrait_ovl_construct(struct Submenu* submenu);
void mHP_haniwaPortrait_ovl_destruct(struct Submenu* submenu);

#endif
