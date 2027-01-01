#include "global.h"
#include "6B3DC0.h"
#include "gfx.h"
#include "game.h"
#include "color.h"
#include "sys_matrix.h"
#include "m_lib.h"
#include "libc/math.h"
#include "m_std_dma.h"
extern u8* D_80106D38_jp[5];
extern s32 D_80106D64_jp[5];
extern s32 D_80106D78_jp[5];
extern s32 D_80106D8C_jp[5];
RomOffset func_80091EC4_jp(s32);


void func_800911E8_jp(GraphicsContext*, Gfx**, s32, xy_t*, xy_t*, s32, s32);

#define mFontSentence_ContProc_set_line_offset func_80091900_jp
#define mFontChar_gppDrawPoly func_800917C8_jp
typedef char FontChar_size_check[(sizeof(FontChar) == 0x40) ? 1 : -1];
typedef char FontChar_color_offset[(offsetof(FontChar, color) == 0x34) ? 1 : -1];
typedef char FontSentence_size_check[(sizeof(FontSentence) == 0x88) ? 1 : -1];
typedef char FontSentence_char_offset[(offsetof(FontSentence, character) == 0x48) ? 1 : -1];
extern xy_t D_80106D30_jp;
void func_80091554_jp(FontChar*, Gfx**);
void func_80091900_jp(FontSentence*, Gfx**);
void func_80091980_jp(FontSentence*, Gfx**);
FontCharControl func_800915A4_jp(s32);
FontSentenceControl func_800919D0_jp(s32);
void func_80092440_jp(Gfx**);
void func_800905D4_jp(Gfx**, s32, s32);
void func_8009167C_jp(FontChar*, GraphicsContext*, Gfx**);
void func_800917C8_jp(FontChar*, GraphicsContext*, Gfx**);
void func_80091C00_jp(FontSentence*, Gfx**);
void func_80091C98_jp(FontSentence*, Game*, Gfx**);
void func_80091DFC_jp(FontSentence*, Gfx**);
void func_80091AB0_jp(FontSentence*, u8*, s32, u32, xy_t*, s32, xy_t*, Color_RGBA8*, s32, u8, s16);
void func_80091E0C_jp(FontSentence*, Game*, Gfx**);

extern s32 D_80106D20_jp;
extern Mtx B_8013A640_jp;
extern MtxF MtxF_clear;
extern s8 D_80106AF0_jp;
extern u8 D_80106AF4_jp[256];
extern u8 B_8013A680_jp[0x6000];
extern s8 D_80106BF4_jp[];
extern s8 D_80106BF5_jp[];
extern Gfx D_80106CB8_jp[];
extern Gfx D_80106DA0_jp[];
extern f32 D_FLT_80106D24_jp[];
#define FONT_CC_FONT 0, 0, 0, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0
#define FONT_CC_NOFONT 0, 0, 0, PRIMITIVE, 0, PRIMITIVE, TEXEL0, PRIMITIVE

f32 func_80090140_jp(s32 code);
s32 func_8009028C_jp(s32 code, s32 cut);
s32 func_8009034C_jp(u8* str);
s32 func_800903A8_jp(char* str, s32 idx);
void func_800903E4_jp(Gfx** gfx);
void func_8009040C_jp(GraphicsContext* gfx, s32 mode);
Gfx* func_80090470_jp(Gfx*, s32, s32, s32, s32);
void func_800904B8_jp(Gfx**, Color_RGBA8*);
Gfx* func_80090564_jp(Gfx*, s32, s32);
f32 func_80090CC0_jp(Game*, char*, s32, f32, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, s32);
void func_80090188_jp(DmaRequest*, OSMesgQueue*, OSMesg*);
void func_80092034_jp(UNK_PTR, OSMesgQueue*, UNK_PTR);


/* Native font texture-load status. */
s32 func_80090120_jp(void) {
    return D_80106AF0_jp;
}

void func_80090130_jp(s32 status) {
    D_80106AF0_jp = status;
}

/* Native glyph width adjustment table; byte is widened to signed int before float conversion. */
f32 func_80090140_jp(s32 code) {
    if (code < 0 || code >= 256) {
        return 0.0f;
    }
    return (s32)D_80106AF4_jp[code];
}

/* GameCube mFont_Get_FontTex_p; native font texture buffer. */
u8* func_80090178_jp(void) {
    return B_8013A680_jp;
}

/* Native font texture transfer, with optional asynchronous request. */
void func_80090188_jp(DmaRequest* req, OSMesgQueue* queue, OSMesg* msg) {
    extern u8 D_BCD000[], D_6000000[];
    extern u8 int_sum_clchest03_hikiura_txt[];
    if (!func_80090120_jp()) {
        u8* tex = func_80090178_jp();
        if (req != NULL && queue != NULL && msg != NULL) {
            osCreateMesgQueue(queue, msg, 1);
            DmaMgr_RequestAsync(req, tex,
                                (RomOffset)int_sum_clchest03_hikiura_txt - (RomOffset)D_6000000 + 8 + (RomOffset)D_BCD000,
                                0x6000, 0, queue, NULL, "../m_font_basic.c", 0xE8);
        } else {
            DmaMgr_RequestSyncDebug(tex,
                                    (RomOffset)int_sum_clchest03_hikiura_txt - (RomOffset)D_6000000 + 8 + (RomOffset)D_BCD000,
                                    0x6000, "../m_font_basic.c", 0xEE);
        }
    }
}

/* GameCube mFont_GetCodeWidth; native nominal width 12. */
s32 func_8009028C_jp(s32 code, s32 cut) {
    s32 adjustment;
    if (cut) {
        adjustment = func_80090140_jp(code);
    } else {
        adjustment = 0;
    }
    return 12 - adjustment;
}

s32 mFont_GetStringWidth(char* str, s32 len, s32 cut) {
    s32 i;
    s32 width = 0;
    for (i = 0; i < len; ++i) {
        s32 glyphWidth = func_8009028C_jp((u8)str[i], cut);
        width += glyphWidth;
    }
    if (width & 1) {
        width++;
    }
    return width;
}

/* GameCube mFont_CodeSize_get; native control prefix and tag. */
s32 func_8009034C_jp(u8* str) {
    s32 size = 1;
    s32 c = *str;
    s32 control;
    if (c == 0x7F) {
        control = str[1];
        if (control >= 0 && control < 97) {
            size = D_80106BF4_jp[control * 2];
        } else {
            size = 2;
        }
    } else if (c == 0x80) {
        size = 2;
    }
    return size;
}

/* GameCube mFont_CodeSize_idx_get */
s32 func_800903A8_jp(char* str, s32 idx) {
    return func_8009034C_jp((u8*)str + idx);
}

/* GameCube mFont_cont_attr_get */
s32 func_800903CC_jp(s32 code) {
    return D_80106BF5_jp[code * 2];
}

/* GameCube mFont_gppSetMode */
void func_800903E4_jp(Gfx** gfx) {
    gSPDisplayList((*gfx)++, D_80106CB8_jp);
}

/* GameCube font display mode wrapper; stock native graphics scope. */
void func_8009040C_jp(GraphicsContext* graph, s32 mode) {
    Gfx* gfx;
    OPEN_DISPS(graph);
    if (mode == 0) {
        gfx = POLY_OPA_DISP;
        func_800903E4_jp(&gfx);
        POLY_OPA_DISP = gfx;
    } else {
        gfx = FONT_DISP;
        func_800903E4_jp(&gfx);
        FONT_DISP = gfx;
    }
    CLOSE_DISPS(graph);
}

/* GameCube mFont_gfxSetPrimColor */
Gfx* func_80090470_jp(Gfx* gfx, s32 r, s32 g, s32 b, s32 a) {
    gDPSetPrimColor(gfx++, 0, 0, r, g, b, a);
    return gfx;
}

/* GameCube mFont_gppSetPrimColor */
void func_800904B8_jp(Gfx** gfx, Color_RGBA8* color) {
    Gfx* g = *gfx;
    gDPSetPrimColor(g++, 0, 0, color->r, color->g, color->b, color->a);
    *gfx = g;
}

/* GameCube mFont_SetPrimColor */
void func_80090504_jp(GraphicsContext* graph, s32 r, s32 g, s32 b, s32 a, s32 mode) {
    if (mode == 0) {
        graph->polyOpa.p = func_80090470_jp(graph->polyOpa.p, r, g, b, a);
    } else {
        graph->font.p = func_80090470_jp(graph->font.p, r, g, b, a);
    }
}

/* GameCube mFont_gfxSetCombineMode */
Gfx* func_80090564_jp(Gfx* gfx, s32 noFont, s32 sync) {
    if (sync) {
        gDPPipeSync(gfx++);
    }
    if (noFont) {
        gDPSetCombineMode(gfx++, FONT_CC_FONT, FONT_CC_NOFONT);
    } else {
        gDPSetCombineMode(gfx++, FONT_CC_FONT, FONT_CC_FONT);
    }
    return gfx;
}

/* GameCube mFont_gppSetCombineMode */
void func_800905D4_jp(Gfx** gfx, s32 noFont, s32 sync) {
    Gfx* g = *gfx;
    if (sync) {
        gDPPipeSync(g++);
    }
    if (noFont) {
        gDPSetCombineMode(g++, FONT_CC_FONT, FONT_CC_NOFONT);
    } else {
        gDPSetCombineMode(g++, FONT_CC_FONT, FONT_CC_FONT);
    }
    *gfx = g;
}

/* GameCube mFont_SetCombineMode */
void func_80090648_jp(GraphicsContext* graph, s32 noFont, s32 mode) {
    if (mode == 0) {
        graph->polyOpa.p = func_80090564_jp(graph->polyOpa.p, noFont, TRUE);
    } else {
        graph->font.p = func_80090564_jp(graph->font.p, noFont, TRUE);
    }
}

/* Native 12x16 glyph tile in the 192-pixel-wide font atlas. */
void func_8009069C_jp(Gfx** gfx, s32 code, s32* s, s32* t, s32* u, s32* v) {
    Gfx* p = *gfx;
    s32 x, y, x2, y2;
    u8* tex = func_80090178_jp();
    gDPSetTextureImage(p++, G_IM_FMT_I, G_IM_SIZ_8b, 96, tex);
    y = (code >> 4) << 4;
    x = (code - y) * 12;
    x2 = x + 11;
    gDPSetTile(p++, G_IM_FMT_I, G_IM_SIZ_8b, ((((x2 - x + 1) >> 1) + 7) >> 3), 0,
               G_TX_LOADTILE, 0, G_TX_CLAMP | G_TX_MIRROR, 0, 0, G_TX_CLAMP | G_TX_MIRROR, 0, 0);
    gDPLoadSync(p++);
    y2 = y + 15;
    gDPLoadTile(p++, G_TX_LOADTILE, x << 1, y << 2, x2 << 1, y2 << 2);
    gDPPipeSync(p++);
    gDPSetTile(p++, G_IM_FMT_I, G_IM_SIZ_4b, ((((x2 - x + 1) >> 1) + 7) >> 3), 0,
               G_TX_RENDERTILE, 0, G_TX_CLAMP | G_TX_MIRROR, 0, 0, G_TX_CLAMP | G_TX_MIRROR, 0, 0);
    gDPSetTileSize(p++, G_TX_RENDERTILE, x << 2, y << 2, x2 << 2, y2 << 2);
    *gfx = p;
    *s = x;
    *t = y;
    *u = x2;
    *v = y2;
}

/* GameCube mFont_SetVertex_dol; native flag is zero. */
void func_80090848_jp(Vtx* vtx, s32 x, s32 y, s32 s, s32 t) {
    vtx->v.ob[0] = x;
    vtx->v.ob[1] = y;
    vtx->v.ob[2] = 0;
    vtx->v.flag = 0;
    vtx->v.tc[0] = s;
    vtx->v.tc[1] = t;
    vtx->v.cn[0] = 0;
    vtx->v.cn[1] = 0;
    vtx->v.cn[2] = 0;
    vtx->v.cn[3] = 0;
}

/* Native centered screen rectangle, clipped before generating the quad. */
f32 func_8009087C_jp(Game* game, f32 x, f32 y, s32 width, s32 height, f32 sx, f32 sy, s32 mode) {
    f32 scaledWidth = width * sx;
    f32 scaledHeight = height * sy;
    f32 nextX = x + scaledWidth;
    f32 posX = x - 160.0f;
    f32 posY = 120.0f - y;
    f32 left = posX;
    f32 top = posY;
    f32 right = left + scaledWidth;
    f32 bottom = top - scaledHeight;
    f32 clipL = 0.0f;
    f32 clipR = 0.0f;
    f32 clipT = 0.0f;
    f32 clipB = 0.0f;
    if (left > 160.0f || top < -120.0f || right < -160.0f || bottom > 120.0f) {
        return nextX;
    }
    {
        f32 diffL = left - -160.0f;
        f32 diffT = top - 120.0f;
        f32 diffR = right - 160.0f;
        f32 diffB = bottom - -120.0f;
        if (left < -160.0f) {
            left = -160.0f;
            clipL -= diffL;
        }
        if (diffT > 0.0f) {
            top = 120.0f;
            clipT += diffT;
        }
        if (diffR > 0.0f) {
            right = 160.0f;
            clipR += diffR;
        }
        if (diffB < 0.0f) {
            bottom = -120.0f;
            clipB -= diffB;
        }
    }
    {
        f32 invX = 1.0f / sx;
        f32 invY = 1.0f / sy;
        s32 s = (s32)(clipL * invX) << 6;
        s32 t = (s32)(clipT * invY) << 6;
        s32 u = (s32)(width - clipR * invX) << 6;
        s32 v = (s32)(height - clipB * invY) << 6;
        s32 lx = left * 16.0f;
        s32 ty = top * 16.0f;
        s32 rx = right * 16.0f;
        s32 by = bottom * 16.0f;
        Vtx* vtx = GRAPH_ALLOC(game->gfxCtx, 4 * sizeof(Vtx));
        Gfx* display = GRAPH_ALLOC_NO_ALIGN(game->gfxCtx, 3 * sizeof(Gfx));
        if (vtx != NULL && display != NULL) {
            func_80090848_jp(vtx++, lx, ty, s, t);
            func_80090848_jp(vtx++, rx, ty, u, t);
            func_80090848_jp(vtx++, rx, by, u, v);
            func_80090848_jp(vtx, lx, by, s, v);
            OPEN_DISPS(game->gfxCtx);
            if (mode == 1) {
                gSPDisplayList(FONT_DISP++, display);
            } else {
                gSPDisplayList(POLY_OPA_DISP++, display);
            }
            CLOSE_DISPS(game->gfxCtx);
            gSPVertex(display++, vtx - 3, 4, 0);
            gSP2Triangles(display++, 0, 2, 1, 0, 0, 3, 2, 0);
            gSPEndDisplayList(display);
        }
    }
    return nextX;
}

/* GameCube mFont_SetLineStrings_AndSpace_new, without the later extra voice arguments. */
f32 func_80090CC0_jp(Game* game, char* str, s32 len, f32 x, f32 y, s32 r, s32 g,
                     s32 b, s32 a, s32 revert, s32 cut, s32 space UNUSED, f32 sx, f32 sy, s32 mode) {
    Gfx* display;
    FontSentence sentence;
    s32 use_opaque = mode == 0;
    u32 flags;
    xy_t pos;
    xy_t scale;
    Color_RGBA8 color;

    if (fabsf(sx) < 0.001f || fabsf(sy) < 0.001f) {
        return 0.0f;
    }
    if (len <= 0) {
        return 0.0f;
    }

    OPEN_DISPS(game->gfxCtx);
    if (use_opaque) {
        display = POLY_OPA_DISP;
    } else {
        display = FONT_DISP;
    }
    flags = 4;
    if (revert) {
        flags |= 2;
    }
    if (cut) {
        flags |= 1;
    }
    pos.x = x;
    pos.y = y;
    scale.x = sx;
    scale.y = sy;
    color.r = r;
    color.g = g;
    color.b = b;
    color.a = a;
    func_80091AB0_jp(&sentence, (u8*)str, len, flags, &pos, 0, &scale, &color, 0, 0, 0);
    func_80091E0C_jp(&sentence, game, &display);
    if (use_opaque) {
        POLY_OPA_DISP = display;
    } else {
        FONT_DISP = display;
    }
    CLOSE_DISPS(game->gfxCtx);
    return sentence.width;
}

f32 mFont_SetLineStrings_AndSpace(Game* game, char* str, s32 len, f32 x, f32 y, s32 r, s32 g,
                                 s32 b, s32 a, s32 revert, s32 cut, s32 space, f32 sx, f32 sy, s32 mode) {
    return func_80090CC0_jp(game, str, len, x, y, r, g, b, a, revert, cut, space, sx, sy, mode);
}

/* GameCube mFont_SetLineStrings */
f32 func_80090E98_jp(Game* game, u8* str, s32 len, f32 x, f32 y, s32 r, s32 g,
                    s32 b, s32 a, s32 revert, s32 cut, f32 sx, f32 sy, s32 mode) {
    return mFont_SetLineStrings_AndSpace(game, (char*)str, len, x, y, r, g, b, a, revert, cut, 0, sx, sy, mode);
}

void mFont_SetMatrix(GraphicsContext* gfxCtx, s32 mode) {
    if (D_80106D20_jp) {
        guOrtho(&B_8013A640_jp, -2560.0f, 2560.0f, -1920.0f, 1920.0f, 400.0f, 2000.0f, 1.0f);
        D_80106D20_jp = FALSE;
    }
    Matrix_push();
    Matrix_put(&MtxF_clear);
    if (mode == 1) {
        gSPMatrix(gfxCtx->font.p++, &B_8013A640_jp, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPMatrix(gfxCtx->font.p++, &Mtx_clear, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    } else {
        gSPMatrix(gfxCtx->polyOpa.p++, &B_8013A640_jp, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPMatrix(gfxCtx->polyOpa.p++, &Mtx_clear, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    }
}

void mFont_UnSetMatrix(GraphicsContext* gfxCtx, s32 type) {
    Matrix_pull();
}

/* GameCube mFont_Main_start */
void func_80091074_jp(GraphicsContext* gfxCtx) {
    func_8009040C_jp(gfxCtx, 1);
}

/* Native next-character horizontal rectangle coordinate. */
f32 func_80091094_jp(s32 code, f32 a, f32 b, f32 d, s32 cut, f32 scale) {
    f32 offset;
    if (cut) {
        offset = func_80090140_jp(code);
    } else {
        offset = 0.0f;
    }
    return (a - d) - (b - offset) + 12.0f * scale;
}

/* Native next-character vertical rectangle coordinate. */
f32 func_80091104_jp(s32 unused, f32 a, f32 b, f32 c, f32 scale) {
    return (a - b) - c + 16.0f * scale;
}

#include "m_rcp.h"
extern void func_8009069C_jp(Gfx**, s32, s32*, s32*, s32*, s32*);
void func_8009113C_jp(GraphicsContext* gfxCtx, Gfx** gfx, s32 code,
                     s32 xl, s32 yl, s32 xh, s32 yh, s32 dsdx, s32 dtdy) {
    Gfx* p = *gfx;
    s32 s, t, u, v;
    func_8009069C_jp(&p, code, &s, &t, &u, &v);
    s <<= 5;
    t <<= 5;
    p = gfx_gSPTextureRectangle1(p, xl, yl, xh, yh, 0, s, t, dsdx, dtdy);
    *gfx = p;
}

/* GameCube mFont_gppDrawCharPoly; native N64 uses unadjusted quad coordinates. */
void func_800911E8_jp(GraphicsContext* gfxCtx, Gfx** gfx, s32 code,
                         xy_t* upperLeft, xy_t* lowerRight, s32 width, s32 height) {
    Gfx* p = *gfx;
    Vtx* vertices = GRAPH_ALLOC(gfxCtx, 4 * sizeof(Vtx));
    s32 s, t, u, v;
    s32 ulx, uly, lrx, lry;
    xy_t vert_tl, vert_br;

    func_8009069C_jp(&p, code, &s, &t, &u, &v);
    vert_tl.x = upperLeft->x - 160.0f;
    vert_tl.y = -(upperLeft->y - 120.0f);
    vert_br.x = lowerRight->x - 160.0f;
    vert_br.y = -(lowerRight->y - 120.0f);
    ulx = (s32)(vert_tl.x * 16.0f);
    uly = (s32)(vert_tl.y * 16.0f);
    lrx = (s32)(vert_br.x * 16.0f);
    lry = (s32)(vert_br.y * 16.0f);
    u = (s + width) << 6;
    v = (t + height) << 6;
    s <<= 6;
    t <<= 6;
    func_80090848_jp(&vertices[0], ulx, uly, s, t);
    func_80090848_jp(&vertices[1], ulx, lry, s, v);
    func_80090848_jp(&vertices[2], lrx, lry, u, v);
    func_80090848_jp(&vertices[3], lrx, uly, u, t);
    gSPVertex(p++, vertices, 4, 0);
    gSP2Triangles(p++, 0, 1, 2, 0, 0, 2, 3, 0);
    *gfx = p;
}

/* GameCube mFontChar_gppDraw_sentence_restore */
void func_800913D4_jp(FontChar* ch, FontSentence* sentence, Gfx** gfx) {
    if (ch->colorCtr > 0) {
        ch->colorCtr--;
        if (ch->colorCtr == 0) {
            rgba_t_move(&ch->color, &sentence->color);
            func_800904B8_jp(gfx, &ch->color);
        }
    }
    if (ch->flags & 4) {
        ch->flags &= ~4;
        ch->flags |= 8;
        ch->scale.x = 1.0f;
        ch->scale.y = 1.0f;
        ch->invScale.x = 1.0f;
        ch->invScale.y = 1.0f;
    }
}

/* GameCube mFontChar_total_scale_reset */
void func_80091470_jp(FontChar* ch, FontSentence* sentence) {
    if (ch->flags & 8) {
        ch->totalScale.x = ch->scale.x * sentence->scale.x * sentence->lineScale;
        ch->totalScale.y = ch->scale.y * sentence->scale.y * sentence->lineScale;
        ch->totalInvScale.x = ch->invScale.x * sentence->invScale.x * sentence->invLineScale;
        ch->totalInvScale.y = ch->invScale.y * sentence->invScale.y * sentence->invLineScale;
        ch->flags &= ~8;
    }
}

/* GameCube mFontChar_ContProc_set_color_char */
void func_800914FC_jp(FontChar* ch, Gfx** gfx) {
    u8* str = ch->str;
    ch->color.r = str[2];
    ch->color.g = str[3];
    ch->color.b = str[4];
    ch->color.a = 255;
    ch->colorCtr = str[5];
    func_800904B8_jp(gfx, &ch->color);
}

/* GameCube mFontChar_ContProc_set_char_scale */
void func_80091554_jp(FontChar* ch, Gfx** gfx) {
    s32 val = ch->str[2];
    f32 scale = val * (1.0f / 32.0f);
    f32 inv = 1.0f / scale;
    ch->flags |= 0xC;
    ch->scale.x = scale;
    ch->scale.y = scale;
    ch->invScale.x = inv;
    ch->invScale.y = inv;
}

/* GameCube mFontChar_cont_proc_get */
FontCharControl func_800915A4_jp(s32 code) {
    if (code == 0x50) {
        return func_800914FC_jp;
    } else if (code == 0x54) {
        return func_80091554_jp;
    }
    return NULL;
}

/* GameCube mFontChar_set */
void func_800915D8_jp(FontChar* ch, u8* str, s32 size, u8 flags, xy_t* pos, xy_t* scale,
                     xy_t* invScale, f32 lineOffset, Color_RGBA8* color) {
    bzero(ch, sizeof(*ch));
    ch->str = str;
    ch->size = size;
    ch->flags = flags;
    ch->pos = *pos;
    ch->scale = *scale;
    ch->invScale = *invScale;
    ch->lineOffset = lineOffset;
    rgba_t_move(&ch->color, color);
}

void func_8009167C_jp(FontChar* ch, GraphicsContext* gfxCtx, Gfx** gfx) {
    s32 xl, yl, xh, yh, dsdx, dtdy;
    f32 offset;
    s32 width, code;
    f32 scaledWidth;
    code = *ch->str;
    offset = -ch->lineOffset;
    yl = (s32)((ch->totalScale.y * offset - offset + ch->pos.y) * 4.0f);
    offset = 16.0f - ch->lineOffset;
    yh = (s32)((ch->totalScale.y * offset - offset + ch->pos.y + 16.0f) * 4.0f);
    xl = (s32)(ch->pos.x * 4.0f);
    width = func_8009028C_jp(code, ch->flags & 1);
    scaledWidth = width * ch->totalScale.x;
    xh = (s32)((ch->pos.x + scaledWidth) * 4.0f);
    ch->width = scaledWidth;
    dsdx = (s32)(ch->totalInvScale.x * 1024.0f);
    dtdy = (s32)(ch->totalInvScale.y * 1024.0f);
    func_8009113C_jp(gfxCtx, gfx, code, xl, yl, xh, yh, dsdx, dtdy);
}

void mFontChar_gppDrawPoly(FontChar* ch,
                      GraphicsContext* gfxCtx, Gfx** gfx) {
    xy_t topLeft;
    xy_t bottomRight;
    f32 offset;
    s32 width;
    f32 scaledWidth;
    s32 code = *ch->str;

    offset = -ch->lineOffset;
    topLeft.y = ch->totalScale.y * offset
                - offset + ch->pos.y;

    offset = 16.0f - ch->lineOffset;
    bottomRight.y = ch->totalScale.y * offset
                    - offset + ch->pos.y + 16.0f;

    topLeft.x = ch->pos.x;

    width = func_8009028C_jp(code, ch->flags & 1);
    scaledWidth = (f32)width * ch->totalScale.x;

    bottomRight.x = ch->pos.x + scaledWidth;
    ch->width = scaledWidth;

    func_800911E8_jp(gfxCtx, gfx, code,
                     &topLeft, &bottomRight, width, 16);
}

/* GameCube mFontChar_gppDraw */
void func_800918A8_jp(FontChar* ch, GraphicsContext* gfxCtx, Gfx** gfx) {
    if (ch->flags & 2) {
        func_800917C8_jp(ch, gfxCtx, gfx);
    } else {
        func_8009167C_jp(ch, gfxCtx, gfx);
    }
}

/* Native font time/scale table lookup. */
f32 func_800918E8_jp(s32 index) {
    return D_FLT_80106D24_jp[index];
}

void mFontSentence_ContProc_set_line_offset(FontSentence* sentence, Gfx** gfx) {
    s32 displacement =
        sentence->str[sentence->idx + 2] - 0x80;
    f32 offset = displacement;

    sentence->yOffset = offset;
    sentence->character.pos.y = sentence->pos.y + offset;
}

/* GameCube mFontSentence_ContProc_set_line_type */
void func_8009193C_jp(FontSentence* sentence, Gfx** gfx) {
    sentence->lineType = sentence->str[sentence->idx + 2];
    sentence->character.lineOffset = func_800918E8_jp(sentence->lineType);
}

/* GameCube mFontSentence_ContProc_set_line_scale */
void func_80091980_jp(FontSentence* sentence, Gfx** gfx) {
    s32 val = sentence->str[sentence->idx + 2];
    f32 scale = val * (1.0f / 32.0f);
    sentence->character.flags |= 8;
    sentence->lineScale = scale;
    sentence->invLineScale = 1.0f / scale;
}

/* GameCube mFontSentence_cont_proc_get */
FontSentenceControl func_800919D0_jp(s32 code) {
    if (code == 0x52) {
        return func_80091900_jp;
    } else if (code == 0x53) {
        return func_8009193C_jp;
    } else if (code == 0x5A) {
        return func_80091980_jp;
    }
    return NULL;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6B3DC0/func_80091A18_jp.s")

/* GameCube mFontSentence_set; native single voice ID. */
void func_80091AB0_jp(FontSentence* sentence, u8* str, s32 len, u32 flags, xy_t* pos,
                     s32 lineType, xy_t* scale, Color_RGBA8* color, s32 sePos, u8 voiceIdx, s16 voiceId) {
    u8 charFlags = 0;
    bzero(sentence, sizeof(*sentence));
    sentence->str = str;
    sentence->len = len;
    sentence->flags = flags;
    sentence->pos = *pos;
    sentence->lineType = lineType;
    sentence->scale = *scale;
    sentence->invScale.x = 1.0f / scale->x;
    sentence->invScale.y = 1.0f / scale->y;
    sentence->lineScale = 1.0f;
    sentence->invLineScale = 1.0f;
    rgba_t_move(&sentence->color, color);
    sentence->voicePos = sePos;
    sentence->voiceIdx = voiceIdx;
    sentence->voiceCharacterId = voiceId;
    if (sentence->flags & 1) {
        charFlags = 1;
    }
    if (sentence->flags & 4) {
        charFlags |= 2;
    }
    charFlags |= 8;
    func_800915D8_jp(&sentence->character, sentence->str, 1, charFlags,
        &sentence->pos, &D_80106D30_jp, &D_80106D30_jp,
        func_800918E8_jp(sentence->lineType), &sentence->color);
}

/* GameCube mFontSentence_gppDraw_before */
void func_80091C00_jp(FontSentence* sentence, Gfx** gfx) {
    if (!(sentence->flags & 8)) {
        if (sentence->flags & 4) {
            func_800903E4_jp(gfx);
        } else {
            func_80092440_jp(gfx);
        }
    }
    if (!(sentence->flags & 16)) {
        func_800905D4_jp(gfx, sentence->flags & 2, FALSE);
    }
    if (!(sentence->flags & 32)) {
        func_800904B8_jp(gfx, &sentence->color);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6B3DC0/func_80091C98_jp.s")

/* GameCube mFontSentence_gppDraw_after; native no-op. */
void func_80091DFC_jp(FontSentence* sentence, Gfx** gfx) {
}

/* GameCube mFontSentence_gppDraw */
void func_80091E0C_jp(FontSentence* sentence, Game* game, Gfx** gfx) {
    func_80091C00_jp(sentence, gfx);
    while (sentence->idx < sentence->len) {
        func_80091C98_jp(sentence, game, gfx);
    }
    func_80091DFC_jp(sentence, gfx);
}

/* GameCube mFont_Get_MarkTex_p. */
u8* func_80091E90_jp(s32 markType) {
    u8* value;
    if (markType < 0 || markType >= 5 || (value = D_80106D38_jp[markType]) == 0) {
        return 0;
    }
    return value;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6B3DC0/func_80091EC4_jp.s")

/* Native mark DMA byte count. */
s32 func_80091F98_jp(s32 markType) {
    s32 value;
    if (markType < 0 || markType >= 5 || (value = D_80106D64_jp[markType]) == 0) {
        return 0;
    }
    return value;
}

/* GameCube mFont_Get_MarkTex_sizeW. */
s32 func_80091FCC_jp(s32 markType) {
    s32 value;
    if (markType < 0 || markType >= 5 || (value = D_80106D78_jp[markType]) == 0) {
        return 0;
    }
    return value;
}

/* GameCube mFont_Get_MarkTex_sizeH. */
s32 func_80092000_jp(s32 markType) {
    s32 value;
    if (markType < 0 || markType >= 5 || (value = D_80106D8C_jp[markType]) == 0) {
        return 0;
    }
    return value;
}

/* Native mark texture transfer, synchronous when no async buffers supplied. */
void func_80092034_jp(UNK_PTR req, OSMesgQueue* queue, UNK_PTR msg) {
    s32 i;
    if (!func_80090120_jp()) {
        if (req != NULL && queue != NULL && msg != NULL) {
            DmaRequest* request = (DmaRequest*)req + 1;
            OSMesgQueue* mq = queue + 1;
            OSMesg* message = (OSMesg*)msg + 1;
            for (i = 0; i < 5; i++) {
                u8* tex = func_80091E90_jp(i);
                RomOffset rom = func_80091EC4_jp(i);
                s32 size = func_80091F98_jp(i);
                if (tex != NULL && rom != 0 && size != 0) {
                    osCreateMesgQueue(mq, message, 1);
                    DmaMgr_RequestAsync(request, tex, rom, size, 0, mq, NULL, "../m_font_mark.c", 279);
                }
                request++;
                mq++;
                message++;
            }
        } else {
            for (i = 0; i < 5; i++) {
                u8* tex = func_80091E90_jp(i);
                RomOffset rom = func_80091EC4_jp(i);
                s32 size = func_80091F98_jp(i);
                if (tex != NULL && rom != 0 && size != 0) {
                    DmaMgr_RequestSyncDebug(tex, rom, size, "../m_font_mark.c", 299);
                }
            }
        }
    }
}

extern f32 func_8009087C_jp(Game*, f32, f32, s32, s32, f32, f32, s32);
f32 mFont_SetMarkChar(Game* game, u8 markType, f32 x, f32 y, s32 r, s32 g, s32 b, s32 a,
                      s32 revert, f32 sx, f32 sy, s32 mode) {
    Gfx* p;
    f32 nextX = x;
    if ((s32)markType < 5) {
        u8* tex = func_80091E90_jp(markType);
        s32 w = func_80091FCC_jp(markType);
        s32 h = func_80092000_jp(markType);
        GraphicsContext* graph = game->gfxCtx;
        Gfx* gfx = GRAPH_ALLOC_NO_ALIGN(graph, sizeof(Gfx) * 9);
        if (tex != NULL && w != 0 && h != 0 && gfx != NULL) {
            func_8009040C_jp(graph, mode);
            func_80090504_jp(graph, r, g, b, a, mode);
            func_80090648_jp(graph, revert, mode);
            OPEN_DISPS(graph);
            if (mode == 1) {
                gSPDisplayList(FONT_DISP++, gfx);
            } else {
                gSPDisplayList(POLY_OPA_DISP++, gfx);
            }
            CLOSE_DISPS(graph);
            p = gfx;
            gDPSetTextureImage(p++, G_IM_FMT_I, G_IM_SIZ_8b, w >> 1, tex);
            gDPSetTile(p++, G_IM_FMT_I, G_IM_SIZ_8b, (((w >> 1) + 7) >> 3), 0, G_TX_LOADTILE, 0,
                       G_TX_CLAMP | G_TX_MIRROR, 0, 0, G_TX_CLAMP | G_TX_MIRROR, 0, 0);
            gDPLoadSync(p++);
            gDPLoadTile(p++, G_TX_LOADTILE, 0, 0, (w - 1) << 1, (h - 1) << 2);
            gDPPipeSync(p++);
            gDPSetTile(p++, G_IM_FMT_I, G_IM_SIZ_4b, (((w >> 1) + 7) >> 3), 0, G_TX_RENDERTILE, 0,
                       G_TX_CLAMP | G_TX_MIRROR, 0, 0, G_TX_CLAMP | G_TX_MIRROR, 0, 0);
            gDPSetTileSize(p++, G_TX_RENDERTILE, 0, 0, (w - 1) << 2, (h - 1) << 2);
            gSPEndDisplayList(p);
            nextX = func_8009087C_jp(game, x, y, w, h, sx, sy, mode);
        }
    }
    return nextX;
}

/* GameCube mFont_gppSetRectMode */
void func_80092440_jp(Gfx** gfx) {
    gSPDisplayList((*gfx)++, D_80106DA0_jp);
}

/* GameCube font display mode wrapper; stock native graphics scope. */
void func_80092468_jp(GraphicsContext* graph, s32 mode) {
    Gfx* gfx;
    OPEN_DISPS(graph);
    if (mode == 0) {
        gfx = POLY_OPA_DISP;
        func_80092440_jp(&gfx);
        POLY_OPA_DISP = gfx;
    } else {
        gfx = FONT_DISP;
        func_80092440_jp(&gfx);
        FONT_DISP = gfx;
    }
    CLOSE_DISPS(graph);
}

/* Native font glyph and mark load setup. */
void func_800924CC_jp(UNK_PTR req, OSMesgQueue queue[], UNK_PTR msg) {
    func_80090188_jp(req, queue, msg);
    func_80092034_jp(req, queue, msg);
    if (req == NULL || queue == NULL || msg == NULL) {
        func_80090130_jp(1);
    }
}

/* GameCube mMsg_CutLeftSpace; retain native space code. */
s32 func_80092538_jp(u8* str, s32 len) {
    u8* dst;
    u8* src;
    s32 i, j;
    for (i = 0; i < len; i++) {
        if (str[i] != 0x20) {
            break;
        }
    }
    if (i == len) {
        return 0;
    } else if (i == 0) {
        return len;
    }
    dst = str;
    src = str + i;
    for (j = i; j < len; j++) {
        *dst++ = *src++;
    }
    for (j = 0; j < i; j++) {
        *dst++ = 0x20;
    }
    return len - i;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6B3DC0/mFont_UnintToString.s")
