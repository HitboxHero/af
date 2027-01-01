#include "global.h"
#include "m_mail.h"

s32 func_80A94AC0_jp(u8* str, s32 len);
s32 func_80A94AFC_jp(u8 c);
u8* func_80A94BA4_jp(u8* str, u8 len);
u8* func_80A94C24_jp(u8* str);
s32 func_80A94C30_jp(u8* str);

typedef struct MailCheckKey {
    u8 trigger;
    u8* str_table;
} MailCheckKey;

extern MailCheckKey D_80A95DD8_jp[98];



/* GameCube mMck_strlen: trim trailing space characters. */
s32 func_80A94AC0_jp(u8* str, s32 len) {
    str += len;

    while (len--) {
        if (*str != 0x20) {
            break;
        }
        str--;
    }
    return len + 1;
}

/* GameCube mMck_cmp_sep. Preserve the native encoded separators. */
s32 func_80A94AFC_jp(u8 c) {
    switch (c) {
        case 0x20:
        case 0x21:
        case 0x2C:
        case 0x2E:
        case 0x3F:
        case 0x81:
        case 0x84:
        case 0x85:
        case 0xC2:
        case 0xCD:
            return TRUE;
        default:
            return FALSE;
    }
}

/* GameCube mMck_search_sep. */
u8* func_80A94BA4_jp(u8* str, u8 len) {
    while (len--) {
        if (func_80A94AFC_jp(str[0]) == TRUE && func_80A94AFC_jp(str[1]) == FALSE) {
            break;
        }
        str++;
    }
    return str;
}

/* GameCube mMck_next_key. */
u8* func_80A94C24_jp(u8* str) {
    return str + 2;
}

/* GameCube mMck_cmp_key: native single-trigger, paired-character table. */
s32 func_80A94C30_jp(u8* str) {
    u8 char0 = str[0];
    u8 char1 = str[1];
    u8 char2 = str[2];
    s32 i;

    for (i = 0; i < 98; i++) {
        u8* str_table = D_80A95DD8_jp[i].str_table;

        if (char0 == D_80A95DD8_jp[i].trigger) {
            for (; str_table[0] != 0x7F; str_table = func_80A94C24_jp(str_table)) {
                if (char1 == str_table[0] && char2 == str_table[1]) {
                    return TRUE;
                }
            }
        }
    }
    return FALSE;
}

s32 mMck_check_key_hit(s32* len, u8* str) {
    s32 i;
    u8* sep;
    s32 str_len;
    s32 matches;
    s32 chars;

    *len = 0;
    i = 0;
    matches = 0;
    chars = 0;
    str_len = func_80A94AC0_jp(str, MAIL_BODY_LEN - 3);

    if (str_len == 0) {
        return 0;
    } else {
        while (i <= str_len) {
            chars++;
            sep = str;

            if (func_80A94C30_jp(sep)) {
                matches++;
            }

            str = func_80A94BA4_jp(sep, str_len - i) + 1;
            i += (s32)(str - sep);
        }
        matches *= 10000;
        *len = chars;
        chars *= 100;
        return matches / chars;
    }
}
