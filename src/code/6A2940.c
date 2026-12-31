#include "global.h"
#include "m_common_data.h"
#include "m_event.h"

typedef struct {
    s32 z;
    s32 x;
} EventPlaceBlock;
s32 func_8007EC54_jp(void);
EventPlaceBlock* func_80080D68_jp(s32 type, u8 id);


u32 func_8007ECA0_jp(void) {
    u16 result = 0;

    if (func_8007EC54_jp()) {
        result = common_data.save.unk_0EE4C;
    }

    return result;
}

s32 func_8007ECD4_jp(void) {
    u16 result = 0;

    if (func_8007EC54_jp()) {
        result = common_data.save.unk_0EE40;
    }

    return result;
}

s32 func_8007ED08_jp(s32 type, s32* blockX, s32* blockZ) {
    EventPlaceBlock* place;

    if (mEv_check_status(type, 0x10)) {
        place = func_80080D68_jp(type, 0x51);

        if (place != NULL) {
            *blockX = place->x;
            *blockZ = place->z;
            return TRUE;
        }
    }

    return FALSE;
}
