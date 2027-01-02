#include "gfx.h"
#include "m_rcp.h"
#include "sys_matrix.h"
#include "code_variables.h"
#include "m_common_data.h"
#include "unknown_structs.h"
#include "global.h"
#include "m_collision_bg.h"
#include "sys_math.h"
#include "sys_math_atan.h"
#include "sys_math3d.h"
#include "m_actor.h"
#include "m_actor_dlftbls.h"
#include "m_field_info.h"
#include "m_name_table.h"
#include "m_lib.h"
s32 func_8007620C_jp(u32);

#define mCoBG_GetHoleNumber_ClData func_80072610_jp
#define mCoBG_Change2PoorAttr func_80074090_jp
#define mCoBG_GetDistPointAndLine2D_Norm func_8006811C_jp
#define mCoBG_GetPointInfoFrontLine func_8006800C_jp
// Source names shared with the GameCube reference, confirmed against the native bodies.
#define mCoBG_UtNum2UtCenterY func_8007249C_jp
#define mCoBG_UtNum2UtCenterY_Keep func_80072530_jp
#define mCoBG_CheckSkySwing func_80072B24_jp
#define mCoBG_GetBgHeightGapBetweenNowDefault func_80072BE8_jp
#define mCoBG_ExistHeightGap_KeepAndNow func_80072C60_jp
#define mCoBG_Wpos2GroundCheckOnly func_800734BC_jp
#define mCoBG_CheckCliffAttr func_80073784_jp
#define mCoBG_WoodSoundEffect func_80073718_jp
#define mCoBG_Wpos2CheckSlateCol func_80073680_jp
#define mCoBG_Ut2SetPlussOffset func_80073970_jp
#define mCoBG_SetAttribute func_80073C38_jp
#define mCoBG_Ut2SetPluss5PointOffset_file func_80073CC0_jp
#define mCoBG_Ut2SetDefaultOffset func_80074174_jp
#define mCoBG_TransCenter func_800749F8_jp
#define mCoBG_UvecInf2PolygonVtx func_80074AA8_jp
#define mCoBG_GetFlatGroundPolygon func_8007532C_jp
#define mCoBG_JudgeStartLineCheck func_80075A10_jp
#define mCoBG_SetWallGroundReverse func_80075AB4_jp
#define mCoBG_MoveActorWithMoveBg_NotOnMoveBg func_800763F0_jp
#define mCoBG_MoveActorWithMoveBg_OnMoveBg func_800763FC_jp
#define mCoBG_MoveActorWithMoveBg func_8007648C_jp
#define mCoBG_GetRevWallPlaneAndVector func_80074BA0_jp
#define mCoBG_GetAreaPolygon func_80074EEC_jp
#define mCoBG_LineGroundCheck func_8007584C_jp
#define mCoBG_MakeLineCheckCollisionData func_80075954_jp
#define mCoBG_Wpos2Attribute func_80070D28_jp
#define mCoBG_RegistSlatingWallVector_AttributeOn_NoSlate func_8006AA94_jp
#define mCoBG_RegistSlatingWallVector_AttributeOff_NoSlate func_8006ACF4_jp
#define mCoBG_MakeForbidAttrVector_DUMMY func_8006AF00_jp
#define mCoBG_ColumnCheckNotOldOnGround_AttrWall func_8006D7F4_jp
#define mCoBG_MakeJumpFlag_NotOldOnGround func_80070990_jp
#define mCoBG_OffsetInRule func_800737D4_jp
#define mCoBG_ChangeBlockBgCheckMode func_800741DC_jp
#define mCoBG_MakeOneColumnCollisionData func_8006C980_jp
#define mCoBG_ColumnCheck_NormalWall func_8006D478_jp
#define mCoBG_ColumnCheckOldOnGround_AttrWall func_8006D65C_jp
#define mCoBG_ColumnCheck_AttrWall func_8006D80C_jp
#define mCoBG_ColumnWallCheck func_8006D854_jp
#define mCoBG_GetBGHeight_Column func_8006D9C0_jp
#define mCoBG_JudgeWallFromVector func_8006DF40_jp
#define mCoBG_RoughCheckWallHeight func_8006DF9C_jp
#define mCoBG_SearchWallFront func_8006E2DC_jp
#define mCoBG_Check45Angle func_8006E30C_jp
#define mCoBG_RegistWallCount func_8006E374_jp
#define mCoBG_MakeHitWallFalg func_8006E4B4_jp
#define mCoBG_SearchColOwnPart func_8006E548_jp
#define mCoBG_MakePartDirectHitWallFlag func_8006E7A4_jp
#define mCoBG_GetWallKind func_8006E8CC_jp
#define mCoBG_Cross2Reverse_NormalWall func_8006E900_jp
#define mCoBG_Cross2Reverse_AttributeWall func_8006EA38_jp
#define mCoBG_Cross2Reverse func_8006EAE8_jp
#define mCoBG_Distance2Reverse_NormalWall func_8006EBA0_jp
#define mCoBG_GetSpecialDistanceReverse func_8006EDC0_jp
#define mCoBG_CheckDistSPCheck func_8006EE70_jp
#define mCoBG_Distance2Reverse_NormalWall_Special func_8006EFB4_jp
#define mCoBG_Distance2Reverse_AttributeWall func_8006F250_jp
#define mCoBG_Distance2Reverse_AttributeWall_Special func_8006F36C_jp
#define mCoBG_Distance2Reverse func_8006F540_jp
#define mCoBG_MergeSortFloat func_8006F62C_jp
#define mCoBG_GetAreaYSlatingUnit func_80070590_jp
#define mCoBG_GetBGHeight_Normal_SlateGround func_80070880_jp
#define mCoBG_GetBGHeight_Normal func_80070950_jp
#define mCoBG_MakeJumpFlag_OldOnGround func_800709A8_jp
#define mCoBG_MakeJumpFlag func_800709E8_jp
#define mCoBG_Pos2UnitPos func_80070A28_jp
#define mCoBG_SearchWaterAttributeFrom4Area func_80070F5C_jp
#define mCoBG_GetBGHeight_NormalColumn func_80070FBC_jp
#define mCoBG_InitBgCheckResult func_800713CC_jp
#define mCoBG_InitBgCheckClass func_80071460_jp
#define mCoBG_ActorFearture2CheckRange func_800715B4_jp
#define mCoBG_MakeActorInf func_80071604_jp
#define mCoBG_GiveRevposToActor func_80071728_jp
#define mCoBG_Wpos2BgUtCenterHeight_AddColumn func_80071AB8_jp
#define mCoBG_CheckPlant func_80072340_jp
#define mCoBG_RotateY func_80067430_jp
#define mCoBG_GetVectorProductin2D func_800674B0_jp
#define mCoBG_JudgeCrossTriangleAndLine2D_XY func_800674D8_jp
#define mCoBG_JudgeCrossTriangleAndLine2D_XZ func_8006755C_jp
#define mCoBG_JudgeCrossTriangleAndLine2D_YZ func_800675E0_jp
#define mCoBG_GetDimension2Idx func_800678AC_jp
#define mCoBG_GetVectorScalar2D func_80067B48_jp
#define mCoBG_GetCrossJudge_2Vector func_80067B70_jp
#define mCoBG_GetCross2Line func_80067CE8_jp
#define mCoBG_Get2VectorAngleF func_80067D98_jp
#define mCoBG_Get2VectorAngleS func_80067EB0_jp
#define mCoBG_GetCrossCircleAndLine2DvectorPlaneXZ_Xyz func_800682F4_jp
#define mCoBG_GetCrossCircleAndLine2D func_800683F4_jp
#define mCoBG_GetReverseVector2D func_8006844C_jp
#define mCoBG_GetUnitVector2D func_8006847C_jp
#define mCoBG_JudgePointInCircle_Xyz func_800684C8_jp
#define mCoBG_JudgePointInCircle func_8006851C_jp
#define mCoBG_GetAbsBiggerF func_80068570_jp
#define mCoBG_GetDeffVec func_800685D4_jp
#define mCoBG_GetNorm_By2Vector func_80068648_jp
#define mCoBG_GetNorm_By3Point func_800686C4_jp
#define mCoBG_SelectBiggerUnint func_80068730_jp
#define mCoBG_SelectSmallerUnint func_8006874C_jp
#define mCoBG_GetMaxOffset func_80068768_jp
#define mCoBG_GetMinOffset func_800687B8_jp
#define mCoBG_RangeCheckLinePoint func_80068808_jp
#define mCoBG_SetLinePos func_800688B4_jp
#define mCoBG_PlusLinePos func_800688D0_jp
#define mCoBG_PlusEqualPos func_800688FC_jp
#define mCoBG_PlussDirectOffset func_80068934_jp
#define mCoBG_SetXyz_t func_800689A4_jp
#define mCoBG_SetXZ func_800689C8_jp
#define mCoBG_Wpos2Upos func_800689E4_jp
#define mCoBG_GetSpeedByWpos func_80069558_jp
#define mCoBG_InitRevpos func_80069680_jp
#define mCoBG_SetTopBtm func_80069EF4_jp
#define mCoBG_JudgeTopAndSet func_8006A13C_jp
#define mCoBG_GetCurrentCenterPosition func_8007071C_jp
#define mCoBG_GetOldCenterPosition func_8007073C_jp
#define mCoBG_CheckPlace_OrgAttr func_800721C8_jp
#define mCoBG_CheckPlace func_800721E4_jp
#define mCoBG_UtCheckPlace func_80072238_jp
#define mCoBG_Unit2CheckNpc func_80072398_jp
#define mCoBG_Wpos2CheckNpc func_800723C4_jp
#define mCoBG_Attr2CheckPoorGround func_80072418_jp
#define mCoBG_Attr2CheckPlaceNpc func_8007244C_jp
#define mCoBG_UtNum2BgAttr func_8007246C_jp
#define mCoBG_Wpos2BgAttribute_Original func_800725C4_jp
#define mCoBG_CheckHole_OrgAttr func_80072880_jp
#define mCoBG_CheckSandHole_ClData func_800728B4_jp
#define mCoBG_BnumUnum2SandHole func_80072938_jp
#define mCoBG_GetSpeedXZ func_800749D0_jp
#define mCoBG_CheckWaterAttribute func_8007620C_jp
#define mCoBG_CheckWaterAttribute_OutOfSea func_80076248_jp
#define mCoBG_WaveCos2BgCheck func_80076270_jp
#define mCoBG_WaveCos func_80076280_jp
#define mCoBG_CheckWaveAttr func_80076358_jp
#define mCoBG_Unit2UnitInfo_OutOfUnitPos func_80068A50_jp
#define mCoBG_Wpos2UnitInfo func_80068BB8_jp
#define mCoBG_GetUnitArea func_80068C88_jp
#define mCoBG_GetArea3Point func_80068F5C_jp
#define mCoBG_GetNormTriangle func_80069280_jp
#define mCoBG_MakeSizeUnitInfo func_8006969C_jp
#define mCoBG_SearchAttribute func_800698C0_jp
#define mCoBG_RegistCollisionWallInfo func_80069948_jp
#define mCoBG_UnitNoName2StartEnd func_800699D8_jp
#define mCoBG_SearchSlateDetail func_80069C00_jp
#define mCoBG_SearchWallFlag func_80069C4C_jp
#define mCoBG_GetUnitVecInf_SlatingWall func_80069F20_jp
#define mCoBG_UtInf2NormalWallVector func_8006A174_jp
#define mCoBG_UtInf2NormalSlateWallVector func_8006A490_jp
#define mCoBG_RegistNormalWallVector_AttributeOn func_8006A6FC_jp
#define mCoBG_UnitInf2NormalVector func_8006A760_jp
#define mCoBG_RegistNormalWallVector_AttributeOff func_8006A7B4_jp
#define mCoBG_RegistSlatingWallVector_AttributeOn_Slate func_8006AAAC_jp
#define mCoBG_RegistSlatingWallVector_AttributeOn func_8006AB50_jp
#define mCoBG_RegistSlatingWallVector_AttributeOff_Slate_NoOldInWater func_8006AB9C_jp
#define mCoBG_RegistSlatingWallVector_AttributeOff_Slate_OldInWater func_8006ABFC_jp
#define mCoBG_RegistSlatingWallVector_AttributeOff_Slate func_8006AC74_jp
#define mCoBG_RegistSlatingWallVector_AttributeOff func_8006AD0C_jp
#define mCoBG_MakeForbidVectorData func_8006ADA8_jp
#define mCoBG_MakeForbidAttrVector func_8006AF14_jp
#define mCoBG_MakeUnitVector func_8006AF54_jp
#define mCoBG_CircleDefenceWallIdx func_8006B1A8_jp
#define mCoBG_MakeCircleDefenceWall func_8006B39C_jp
#define mCoBG_JudgeMoveBgGroundCheck func_8006B5C0_jp
#define mCoBG_InitMoveBgContact func_8006B92C_jp
#define mCoBG_Idx2RegistPointer func_8006BAA8_jp
#define mCoBG_InitMoveBgData func_8006BB64_jp
#define mCoBG_SetBaseOffset func_8006BB9C_jp
#define mCoBG_MakeCommonData func_8006BBE8_jp
#define mCoBG_GetNorm func_8006BBF8_jp
#define mCoBG_SetMoveBgHeightInf func_8006BC20_jp
#define mCoBG_SetMoveBgContactSide func_8006BC54_jp
#define mCoBG_SetMoveBgContactOn func_8006BCB8_jp
#define mCoBG_RotateMoveBgCollisionData func_8006BE78_jp
#define mCoBG_SizeData2CollisionData func_8006BF0C_jp
#define mCoBG_MakeMoveBgVector func_8006C4B4_jp
#define mCoBG_CalcTimerDecalCircleOne func_8006C634_jp
#define mCoBG_RegistDecalCircle func_8006C7B4_jp
#define mCoBG_InitDecalCircle func_8006C8D0_jp
#define mCoBG_CrossOffDecalCircle func_8006C910_jp

typedef struct {
    f32 start_top;
    f32 start_btm;
    f32 end_top;
    f32 end_btm;
} mCoBG_WallBounds_c;

typedef struct {
    mCoBG_unkStructUnion* collision;
    f32 leftUp_offset;
    f32 leftDown_offset;
    f32 rightDown_offset;
    f32 rightUp_offset;
    f32 base_height;
    f32 unit_pos[2];
    s32 ut_x;
    s32 ut_z;
    u32 slate_flag;
    u8 attribute;
    u16 item;
} mCoBG_UnitInfo_c;

typedef struct {
    s16 name;
    s16 angle;
} mCoBG_side_contact_c;

typedef struct {
    s16 name;
} mCoBG_on_contact_c;

typedef struct {
    mCoBG_on_contact_c contact[5];
    s32 count;
} mCoBG_on_contact_info_c;

typedef struct {
    mCoBG_side_contact_c side_contact[5];
    s32 side_count;
    mCoBG_on_contact_info_c on_contact;
} mCoBG_bg_contact_c;

typedef struct {
    f32 right_size;
    f32 left_size;
    f32 up_size;
    f32 down_size;
} mCoBG_bg_size_c;

typedef struct {
    xyz_t* wpos;
    xyz_t* last_wpos;
    s16* angle_y;
    mCoBG_bg_contact_c* contact;
    mCoBG_bg_size_c* bg_size;
    xyz_t* base_ofs;
    f32 height;
    u32 attribute;
    f32 active_dist;
    f32* scale_percent;
} mCoBG_bg_regist_c;

typedef struct {
    f32 start[2];
    f32 end[2];
    mCoBG_WallBounds_c wall_bounds;
    f32 normal[2];
    s16 normal_angle;
    u8 wall_name;
    mCoBG_bg_regist_c* regist_p;
    u8 atr_wall;
} mCoBG_unit_vec_info_c;

typedef struct {
    xyz_t pos;
    f32 height;
    f32 radius;
    s16 atr_wall;
    s32 ux;
    s32 uz;
} mCoBG_column_c;

typedef struct {
    f32 start[2];
    f32 end[2];
} mCoBG_angle_vec_info_c;

typedef struct {
    s32 unit_count;
    mCoBG_unit_vec_info_c unit[128];
    s32 col_count;
    mCoBG_column_c column[16];
    mCoBG_angle_vec_info_c angle_vec;
} mCoBG_vec_info_c;

typedef struct {
    mCoBG_bg_regist_c* regist_p[64];
    s32 count;
} mCoBG_mBgMgr_c;

enum { mCoBG_AREA_N, mCoBG_AREA_W, mCoBG_AREA_S, mCoBG_AREA_E };
enum { mCoBG_WALL_UP, mCoBG_WALL_LEFT, mCoBG_WALL_DOWN, mCoBG_WALL_RIGHT,
       mCoBG_WALL_SLATE_UP, mCoBG_WALL_SLATE_DOWN };

typedef struct {
    xyz_t pos;
    s32 in_use;
    f32 start_radius;
    f32 end_radius;
    f32 now_radius;
    s16 start_timer;
    s16 now_timer;
} mCoBG_regist_circle_info_c;

// Original N64 has one decal-circle slot (later GC has three).
extern mCoBG_regist_circle_info_c B_80123F80_jp[1];
extern mCoBG_column_c B_80123FA0_jp[1];
extern s32 D_801041AC_jp;
f32 func_8006C5A8_jp(s16, s16, s16, f32, f32);
void mCoBG_CalcTimerDecalCircleOne(mCoBG_regist_circle_info_c*, mCoBG_column_c*);
f32 func_800DAE2C_jp(f32, f32, f32, f32);
extern mCoBG_bg_size_c* D_8010415C_jp[6];
extern mCoBG_mBgMgr_c B_80126D60_jp;
extern s32 B_80126E60_jp;
extern mCoBG_vec_info_c B_801250E0_jp;
typedef struct {
    f32 top;
    f32 bot;
} mCoBG_WallHeight_c;

typedef struct {
    s16 name;
    u8 check_type;
    u8 old_on_ground;
    u8 unk04;
    u8 old_in_water;
    mCoBG_CheckResult* check_res_p;
    f32 speed_xz0[2];
    f32 speed_xz1[2];
    xyz_t center_pos;
    xyz_t old_center_pos;
    xyz_t rev_pos;
    f32 range;
    f32 ground_dist;
    f32 old_ground_y;
    f32 ground_y;
    mCoBG_WallHeight_c wall_height;
    mCoBG_WallInfo wall_info[2];
    s16 ut_count;
    u32 unk64;
} mCoBG_ActorInf_c;

extern mCoBG_ActorInf_c B_FLT_80126CF8_jp;
void mCoBG_UnitNoName2StartEnd(f32*, f32*, f32, f32, u8, u8);
u8 mCoBG_SearchWallFlag(mCoBG_unit_vec_info_c*, mCoBG_UnitInfo_c*, mCoBG_UnitInfo_c*, u8);
extern xyz_t D_80103F10_jp;
extern xyz_t D_80103F1C_jp, D_80103F28_jp, D_80103F34_jp;
typedef struct {
    f32 t0;
    f32 t1;
} mCoBG_tab_c;
extern mCoBG_tab_c D_80103D60_jp[];
extern f32* D_80104194_jp[];
s32 mCoBG_JudgeMoveBgGroundCheck(f32*, f32*, f32);
void mCoBG_RotateMoveBgCollisionData(mCoBG_unit_vec_info_c*, f32);
void mCoBG_SizeData2CollisionData(mCoBG_bg_regist_c*, mCoBG_vec_info_c*, u8, s32);
typedef struct {
    s16 norm_angle;
    f32 norm[2];
    u8 wall_name;
} mCoBG_forbid_vec_data_c;

typedef struct {
    s32 dx;
    s32 dz;
    s16 normal_angle0;
    f32 normal0[2];
    u8 wall_name0;
    s16 normal_angle1;
    f32 normal1[2];
    u8 wall_name1;
} mCoBG_defence_wall_info_c;

extern u8 D_80103F40_jp[], D_80103F4C_jp[], D_80103F68_jp[];
u8* func_8006AD58_jp(s32);
s32 mCoBG_CircleDefenceWallIdx(s32, s32, s16*, f32*, u8*, s16*, f32*, u8*);
extern s16 D_80103E04_jp[][2]; // forbidden wall indices by terrain attribute
extern mCoBG_forbid_vec_data_c D_80103D84_jp[]; // forbidden wall normals and names
extern mCoBG_defence_wall_info_c D_80103FDC_jp[8]; // neighbor-direction defense wall normals
extern void (*D_80103FB4_jp[])(mCoBG_unit_vec_info_c*, mCoBG_UnitInfo_c*, s32*, u8);
extern void (*D_80103FC4_jp[])(mCoBG_vec_info_c*, mCoBG_UnitInfo_c*, mCoBG_UnitInfo_c*, s16, u8, s16);
extern void (*D_80103FCC_jp[])(mCoBG_vec_info_c*, mCoBG_UnitInfo_c*, u8, s16);
extern void (*D_80103FD4_jp[])(mCoBG_vec_info_c*, mCoBG_UnitInfo_c*, u8);

extern void (*D_80103F9C_jp[])(mCoBG_vec_info_c*, mCoBG_UnitInfo_c*, mCoBG_UnitInfo_c*, s16, u8);
extern void (*D_80103FA4_jp[])(mCoBG_vec_info_c*, mCoBG_UnitInfo_c*, mCoBG_UnitInfo_c*, s16, u8);
extern void (*D_80103FAC_jp[])(mCoBG_vec_info_c*, mCoBG_UnitInfo_c*, u8, s16);
extern void (*D_80103FBC_jp[])(mCoBG_vec_info_c*, mCoBG_UnitInfo_c*, u8, s16);
f32 func_8008907C_jp(s32, s32);
u8 func_800898F4_jp(s32, s32);
s32 func_8006B664_jp(f32*, const xyz_t*);
extern s_xyz D_80104318_jp;
extern xyz_t D_80104320_jp;
u16* func_8008A410_jp(s32, s32);
void mCoBG_Unit2UnitInfo_OutOfUnitPos(mCoBG_UnitInfo_c*, s32, s32);
void func_80068D10_jp(s_xyz*, f32*, f32*, f32*, s16);
void mCoBG_GetArea3Point(s16, f32*, f32*, f32*, mCoBG_unkStructUnion*);
u32 mCoBG_Wpos2Attribute(xyz_t, s8*);
extern const xyz_t RO_80116464_jp;
typedef struct {
    xyz_t low;
    xyz_t high;
} mCoBG_wave_c;
/* The original data group starts with a wave record, then bridge and bank area tables. */
typedef struct {
    mCoBG_wave_c wave;
    u8 bridge_water[6][4];
    u8 bank_water[4][4];
} mCoBG_wave_tables_c;
extern mCoBG_wave_tables_c D_80104290_jp;
typedef char WaveTableBridgeOffsetCheck[(offsetof(mCoBG_wave_tables_c, bridge_water) == 0x18) ? 1 : -1];
typedef char WaveTableBankOffsetCheck[(offsetof(mCoBG_wave_tables_c, bank_water) == 0x30) ? 1 : -1];
u32 func_80070C68_jp(u32, xyz_t*);
extern s_xyz B_80123FCC_jp;
extern u8 D_801042D0_jp[];
extern f32 B_80126D0C_jp[2];
f32 mCoBG_GetBGHeight_Normal(s_xyz*, mCoBG_UnitInfo_c*);

u8 mCoBG_SearchSlateDetail(mCoBG_unkStruct*);
void mCoBG_GetUnitVecInf_SlatingWall(mCoBG_unit_vec_info_c*, mCoBG_UnitInfo_c*, u8, u8);
void mCoBG_MakeForbidVectorData(mCoBG_vec_info_c*, mCoBG_UnitInfo_c*, u8);

// The original target's pointer/word alignment and field offsets are ABI constraints.
typedef char CollisionDataSizeCheck[(sizeof(mCoBG_unkStructUnion) == 0x4) ? 1 : -1];
typedef char UnitInfoSizeCheck[(sizeof(mCoBG_UnitInfo_c) == 0x30) ? 1 : -1];
typedef char UnitInfoUnitPosCheck[(offsetof(mCoBG_UnitInfo_c, unit_pos) == 0x18) ? 1 : -1];
typedef char UnitInfoCoordinateCheck[(offsetof(mCoBG_UnitInfo_c, ut_x) == 0x20) ? 1 : -1];
typedef char UnitInfoItemCheck[(offsetof(mCoBG_UnitInfo_c, item) == 0x2E) ? 1 : -1];
typedef char WallVectorSizeCheck[(sizeof(mCoBG_unit_vec_info_c) == 0x34) ? 1 : -1];
typedef char WallVectorBoundsCheck[(offsetof(mCoBG_unit_vec_info_c, wall_bounds) == 0x10) ? 1 : -1];
typedef char WallVectorContactCheck[(offsetof(mCoBG_unit_vec_info_c, regist_p) == 0x2C) ? 1 : -1];
typedef char WallVectorAttributeCheck[(offsetof(mCoBG_unit_vec_info_c, atr_wall) == 0x30) ? 1 : -1];
typedef char ColumnSizeCheck[(sizeof(mCoBG_column_c) == 0x20) ? 1 : -1];
typedef char ColumnCountCheck[(offsetof(mCoBG_vec_info_c, col_count) == 0x1A04) ? 1 : -1];
typedef char CollisionVectorInfoSizeCheck[(sizeof(mCoBG_vec_info_c) == 0x1C18) ? 1 : -1];
typedef char MoveBgContactSizeCheck[(sizeof(mCoBG_bg_contact_c) == 0x28) ? 1 : -1];
typedef char MoveBgRegistSizeCheck[(sizeof(mCoBG_bg_regist_c) == 0x28) ? 1 : -1];
typedef char MoveBgMgrSizeCheck[(sizeof(mCoBG_mBgMgr_c) == 0x104) ? 1 : -1];
typedef char ActorInfoSizeCheck[(sizeof(mCoBG_ActorInf_c) == 0x68) ? 1 : -1];
typedef char ActorInfoWallHeightCheck[(offsetof(mCoBG_ActorInf_c, wall_height) == 0x50) ? 1 : -1];
typedef char DecalInfoSizeCheck[(sizeof(mCoBG_regist_circle_info_c) == 0x20) ? 1 : -1];
typedef char DecalInfoTimerCheck[(offsetof(mCoBG_regist_circle_info_c, now_timer) == 0x1E) ? 1 : -1];
typedef char GroundHeightOffsetCheck[(offsetof(mCoBG_Check, groundY) == 0x20) ? 1 : -1];

typedef void (*mCoBG_ATR_COLUMN_SUB_PROC)(xyz_t*, mCoBG_ActorInf_c*, const xyz_t*, const xyz_t*, mCoBG_column_c*);
typedef void (*mCoBG_WALL_CHECK_PROC)(xyz_t*, mCoBG_ActorInf_c*, const xyz_t*, const xyz_t*, mCoBG_column_c*, s16);

extern mCoBG_ATR_COLUMN_SUB_PROC D_801041B0_jp[];
extern mCoBG_WALL_CHECK_PROC D_801041C4_jp[];
extern xyz_t D_801041B8_jp, D_801041CC_jp, D_801041D8_jp;
extern xyz_t B_80123FC0_jp;

s32 mCoBG_MakeOneColumnCollisionData(mCoBG_column_c*, mCoBG_UnitInfo_c*, s32, u16, u16);
s32 func_80067F50_jp(f32*, f32*, f32*, f32*);
s32 func_8006E0AC_jp(mCoBG_WallHeight_c*, f32, mCoBG_unit_vec_info_c*, f32*);
s32 mCoBG_Check45Angle(s16, s16);
void mCoBG_SearchColOwnPart(s16, s16, mCoBG_Check*, s16);
enum {
    mCoBG_WALL_KIND_NORMAL,
    mCoBG_WALL_KIND_ATTRIBUTE,
    mCoBG_WALL_KIND_MOVE
};
enum {
    mCoBG_HIT_WALL = 1,
    mCoBG_HIT_WALL_FRONT = 2,
    mCoBG_HIT_WALL_RIGHT = 4,
    mCoBG_HIT_WALL_LEFT = 8,
    mCoBG_HIT_WALL_BACK = 16
};

typedef void (*mCoBG_CROSS_REV_PROC)(f32*, mCoBG_unit_vec_info_c*, f32*, f32*, mCoBG_ActorInf_c*, Actor*);
typedef s32 (*mCoBG_DIST_REV_PROC)(f32*, mCoBG_unit_vec_info_c*, f32*, f32*, mCoBG_ActorInf_c*, Actor*);
typedef f32 (*mCoBG_GET_BG_Y_NORMAL_PROC)(s_xyz*, mCoBG_UnitInfo_c*);
typedef void (*mCoBG_MAKE_JUMP_FLAG_PROC)(mCoBG_CheckResult*, mCoBG_ActorInf_c*, xyz_t*, f32);
extern mCoBG_CROSS_REV_PROC D_801041E4_jp[];
extern mCoBG_DIST_REV_PROC D_801041F0_jp[], D_801041FC_jp[];
extern mCoBG_GET_BG_Y_NORMAL_PROC D_80104220_jp[];
extern mCoBG_MAKE_JUMP_FLAG_PROC D_80104228_jp[];
extern f32 B_FLT_80124170_jp[], B_FLT_80124278_jp[];
s32 mCoBG_GetDistPointAndLine2D_Norm(f32*, f32*, f32*, f32*, f32*);
s32 func_8006E0AC_jp(mCoBG_WallHeight_c*, f32, mCoBG_unit_vec_info_c*, f32*);
f32 func_800694DC_jp(xyz_t*, mCoBG_UnitInfo_c*);

extern u8 D_8010432C_jp[]; // terrain action flags
extern mCoBG_UnitInfo_c B_80124780_jp[50];

extern xyz_t D_8010451C_jp;
extern xyz_t D_80104528_jp;
extern xyz_t D_801045C8_jp;
extern xyz_t D_801045D4_jp;
extern xyz_t D_801045E0_jp;
extern xyz_t D_801045EC_jp;
extern s_xyz D_80104688_jp;


xyz_t func_800743EC_jp(Actor*, const xyz_t*, f32, f32,
                        f32, f32);

void func_80069580_jp(Actor*, xyz_t, s16);

void func_80071064_jp(xyz_t*, mCoBG_ActorInf_c*, Actor*,
                      f32, mCoBG_CheckResult*, s_xyz*, s16);

void func_80070290_jp(Actor*, mCoBG_ActorInf_c*, s16,
                      mCoBG_Check*);

void func_8006D3B0_jp(mCoBG_column_c*, s32*,
                      mCoBG_UnitInfo_c*, s32, s32, u16, u16);

s32 func_80074D88_jp(xyz_t*, xyz_t, xyz_t);

s32 func_8006DA1C_jp(xyz_t*, mCoBG_column_c*, s32,
                     const xyz_t*, const xyz_t*);

s32 func_8006DE00_jp(xyz_t*, mCoBG_column_c*, s32,
                     const xyz_t*, const xyz_t*);


extern xyz_t D_80104550_jp, D_801045BC_jp;
s32 func_80067954_jp(xyz_t*, xyz_t, xyz_t, xyz_t, xyz_t, xyz_t);
s32 func_800753B8_jp(xyz_t*, mCoBG_UnitInfo_c*, xyz_t, xyz_t);

extern char RO_801164B4_jp[];
extern xyz_t D_801044F0_jp, D_801044FC_jp;
extern mCoBG_unkStruct2 D_80104510_jp;
extern xyz_t D_FLT_80104568_jp[2][3];
extern void (*D_80104674_jp[])(Actor*);
f32 mCoBG_GetBgHeightGapBetweenNowDefault(xyz_t);
extern u32 D_80104518_jp;
extern f32 D_FLT_801045F8_jp;
s32 mCoBG_Attr2CheckPlaceNpc(u32);
s32 mCoBG_GetHoleNumber_ClData(mCoBG_unkStructUnion*);

extern xyz_t D_80103EA4_jp; // zero-valued point used to initialize intersection outputs
extern xyz_t D_FLT_80103EB0_jp[]; // eight neighboring-unit offsets
extern f32 B_80124150_jp[]; // three-component normal calculation scratch
extern f32 B_80124160_jp[]; // three-component normal calculation scratch

s32 func_8006818C_jp(f32*, f32*, f32*, f32*, f32*, f32);
s32 mCoBG_GetPointInfoFrontLine(f32*, f32*, f32*);

void mCoBG_RotateY(f32* pos, f32 rad) {
    f32 p[2];
    f32 cos;
    f32 sin;

    cos = cosf_table(rad);
    sin = sinf_table(rad);
    p[0] = pos[0];
    p[1] = pos[1];
    pos[0] = p[0] * cos + p[1] * sin;
    pos[1] = -p[0] * sin + p[1] * cos;
}

f32 mCoBG_GetVectorProductin2D(f32* a, f32* b) {
    return a[0] * b[1] - a[1] * b[0];
}

void mCoBG_JudgeCrossTriangleAndLine2D_XY(f32* m0, f32* m1, const xyz_t* v0, const xyz_t* v1, const xyz_t* v2) {
    *m0 = (v0->x * v1->y - v0->y * v1->x) * (v0->x * v2->y - v0->y * v2->x);
    *m1 = (v2->x * v0->y - v2->y * v0->x) * (v2->x * v1->y - v2->y * v1->x);
}

void mCoBG_JudgeCrossTriangleAndLine2D_XZ(f32* m0, f32* m1, const xyz_t* v0, const xyz_t* v1, const xyz_t* v2) {
    *m0 = (v0->x * v1->z - v0->z * v1->x) * (v0->x * v2->z - v0->z * v2->x);
    *m1 = (v2->x * v0->z - v2->z * v0->x) * (v2->x * v1->z - v2->z * v1->x);
}

void mCoBG_JudgeCrossTriangleAndLine2D_YZ(f32* m0, f32* m1, const xyz_t* v0, const xyz_t* v1, const xyz_t* v2) {
    *m0 = (v0->y * v1->z - v0->z * v1->y) * (v0->y * v2->z - v0->z * v2->y);
    *m1 = (v2->y * v0->z - v2->z * v0->y) * (v2->y * v1->z - v2->z * v1->y);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80067664_jp.s")

enum {
    mCoBG_DIM_XY,
    mCoBG_DIM_XZ,
    mCoBG_DIM_YZ,
    mCoBG_DIM_ALL
};

s32 mCoBG_GetDimension2Idx(f32 p0, f32 p1, f32 p2) {
    if ((fabsf(p0) < 0.008f) && (fabsf(p2) < 0.008f)) {
        return mCoBG_DIM_XZ;
    }

    if ((fabsf(p0) < 0.008f) && (fabsf(p1) < 0.008f)) {
        return mCoBG_DIM_XY;
    }

    if ((fabsf(p1) < 0.008f) && (fabsf(p2) < 0.008f)) {
        return mCoBG_DIM_YZ;
    }

    return mCoBG_DIM_ALL;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80067954_jp.s")

f32 mCoBG_GetVectorScalar2D(f32* a, f32* b) {
    return a[0] * b[0] + a[1] * b[1];
}

s32 mCoBG_GetCrossJudge_2Vector(f32* vec0_p0, f32* vec0_p1, f32* vec1_p0, f32* vec1_p1) {
    f32 v0[2];
    f32 v1[2];
    f32 v2[2];
    f32 product0;
    f32 product1;

    v0[0] = vec1_p1[0] - vec0_p0[0];
    v0[1] = vec1_p1[1] - vec0_p0[1];
    v1[0] = vec0_p1[0] - vec0_p0[0];
    v1[1] = vec0_p1[1] - vec0_p0[1];
    v2[0] = vec1_p0[0] - vec0_p0[0];
    v2[1] = vec1_p0[1] - vec0_p0[1];
    product0 = mCoBG_GetVectorProductin2D(v1, v0) * mCoBG_GetVectorProductin2D(v1, v2);

    v0[0] = vec0_p1[0] - vec1_p0[0];
    v0[1] = vec0_p1[1] - vec1_p0[1];
    v1[0] = vec1_p1[0] - vec1_p0[0];
    v1[1] = vec1_p1[1] - vec1_p0[1];
    v2[0] = vec0_p0[0] - vec1_p0[0];
    v2[1] = vec0_p0[1] - vec1_p0[1];
    product1 = mCoBG_GetVectorProductin2D(v1, v0) * mCoBG_GetVectorProductin2D(v1, v2);

    if (product0 < 0.0f && product1 < 0.0f) {
        return TRUE;
    }

    return FALSE;
}

void mCoBG_GetCross2Line(f32* cross,
                                f32* line0_p0,
                                f32* line0_p1,
                                f32* line1_p0,
                                f32* line1_p1)
{
    f32 t;
    f32 vec[2];

    vec[0] = line0_p1[0] - line0_p0[0];
    vec[1] = line0_p1[1] - line0_p0[1];

    t =
      (
          ( ( line1_p0[0] - line0_p0[0] ) * ( line1_p1[1] - line1_p0[1] ) ) +
          ( ( line1_p1[0] - line1_p0[0] ) * ( line0_p0[1] - line1_p0[1] ) )
      )
      /
      (
          ( (line1_p1[1] - line1_p0[1]) * ( line0_p1[0] - line0_p0[0] ) ) -
          ( (line0_p1[1] - line0_p0[1]) * ( line1_p1[0] - line1_p0[0] ) )
      );

    cross[0] = line0_p0[0] + t * vec[0];
    cross[1] = line0_p0[1] + t * vec[1];
}

enum {
    mCoBG_UNIT_RADIAN,
    mCoBG_UNIT_DEGREE
};

f32 mCoBG_Get2VectorAngleF(f32* v0, f32* v1, u8 unit) {
    if (v0[0] != 0.0f || v0[1] != 0.0f || v1[0] != 0.0f || v1[1] != 0.0f) {
        switch (unit) {
            case mCoBG_UNIT_RADIAN:
                return atanf_table(mCoBG_GetVectorScalar2D(v0, v1), mCoBG_GetVectorProductin2D(v0, v1));
            case mCoBG_UNIT_DEGREE:
                return (atanf_table(mCoBG_GetVectorScalar2D(v0, v1), mCoBG_GetVectorProductin2D(v0, v1)) * 57.29577637f);
            default:
                return 1.0f;
        }
    }

    return 1.0f;
}

s16 mCoBG_Get2VectorAngleS(f32* v0, f32* v1) {
    if (v0[0] != 0.0f || v0[1] != 0.0f || v1[0] != 0.0f || v1[1] != 0.0f) {
        return atans_table(mCoBG_GetVectorScalar2D(v0, v1), mCoBG_GetVectorProductin2D(v0, v1));
    }

    return 1;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80067F50_jp.s")

s32 mCoBG_GetPointInfoFrontLine(f32* start, f32* point,
                     f32* normal) {
    f32 a = normal[0];
    f32 b = normal[1];
    f32 x = start[0] * a;
    f32 z = start[1] * b;
    s32 result = FALSE;

    f32 d = (a * point[0] + b * point[1]) - (x + z);
    if (d >= 0.0f) {
        return TRUE;
    }

    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006806C_jp.s")

s32 mCoBG_GetDistPointAndLine2D_Norm(f32* dist, f32* line0,
                     f32* line1, f32* normal,
                     f32* point) {
    f32 a = normal[0];
    f32 b = normal[1];
    f32 x = line0[0] * a;
    f32 z = line0[1] * b;
    f32 d = (a * point[0] + b * point[1]) - (x + z);

    *dist = d >= 0.0f ? d : -d;
    return TRUE;
}

s32 func_8006818C_jp(f32* cross0, f32* cross1,
                     f32* point, f32* vec,
                     f32* center, f32 radius) {
    f32 A = SQ(vec[0]) + SQ(vec[1]);
    f32 B = 2.0f *
        (vec[0] * point[0] -
         vec[0] * center[0] +
         vec[1] * point[1] -
         vec[1] * center[1]);
    f32 C = SQ(point[0] - center[0]) +
            SQ(point[1] - center[1]) -
            SQ(radius);
    f32 R = SQ(B) - 4.0f * A * C;
    f32 t;

    if (R >= 0.0f) {
        f32 zero = 0.0f;
        f32 root = sqrtf(R) >= zero ? sqrtf(R) : -sqrtf(R);

        if (A != zero) {
            t = (-B + root) / (2.0f * A);

            cross0[0] = point[0] + t * vec[0];
            cross0[1] = point[1] + t * vec[1];
            t = (-B - root) / (2.0f * A);
            cross1[0] = point[0] + t * vec[0];
            cross1[1] = point[1] + t * vec[1];

            return TRUE;
        }
    }

    return FALSE;
}


s32 mCoBG_GetCrossCircleAndLine2DvectorPlaneXZ_Xyz(xyz_t* cross1, xyz_t* cross2, const xyz_t* point, const xyz_t* vec, const xyz_t* center, f32 radius) {

    f32 cross1_xz[2];
    f32 cross2_xz[2];
    f32 point_xz[2];
    f32 vec_xz[2];
    f32 center_xz[2];

    *cross1 = D_80103EA4_jp;
    *cross2 = D_80103EA4_jp;

    point_xz[0] = point->x;
    point_xz[1] = point->z;
    vec_xz[0] = vec->x;
    vec_xz[1] = vec->z;
    center_xz[0] = center->x;
    center_xz[1] = center->z;

    if (func_8006818C_jp(cross1_xz, cross2_xz, point_xz, vec_xz, center_xz, radius)) {
        cross1->x = cross1_xz[0];
        cross1->z = cross1_xz[1];
        cross2->x = cross2_xz[0];
        cross2->z = cross2_xz[1];
        return TRUE;
    }

    return FALSE;
}

s32 mCoBG_GetCrossCircleAndLine2D(f32* cross0, f32* cross1, f32* p0, f32* p1, f32* center, f32 radius) {
    f32 vec[2];

    vec[0] = p1[0] - p0[0];
    vec[1] = p1[1] - p0[1];
    return func_8006818C_jp(cross0, cross1, p0, vec, center, radius);
}

void mCoBG_GetReverseVector2D(f32* vec) {
    vec[0] *= -1.0f;
    vec[1] *= -1.0f;
}

void mCoBG_GetUnitVector2D(f32* vec) {
    f32 len = sqrtf(vec[0] * vec[0] + vec[1] * vec[1]);

    if (!(fabsf(len) < 0.008f)) {
        vec[0] /= len;
        vec[1] /= len;
    }
}

s32 mCoBG_JudgePointInCircle_Xyz(const xyz_t* pos, const xyz_t* center, f32 radius) {
    f32 dx = pos->x - center->x;
    f32 dz = pos->z - center->z;

    if (dx * dx + dz * dz <= radius * radius) {
        return TRUE;
    }
    return FALSE;
}

s32 mCoBG_JudgePointInCircle(f32* pos, f32* center, f32 radius) {
    f32 dx = pos[0] - center[0];
    f32 dz = pos[1] - center[1];

    if (dx * dx + dz * dz <= radius * radius) {
        return TRUE;
    }
    return FALSE;
}

f32 mCoBG_GetAbsBiggerF(f32 a, f32 b) {
    if ((a >= 0.0f ? a : -a) > (b >= 0.0f ? b : -b)) {
        return a;
    }
    return b;
}

void mCoBG_GetDeffVec(f32* a, f32* b, f32* c, f32* ab, f32* bc) {
    ab[0] = a[0] - b[0];
    bc[0] = b[0] - c[0];
    ab[1] = a[1] - b[1];
    bc[1] = b[1] - c[1];
    ab[2] = a[2] - b[2];
    bc[2] = b[2] - c[2];
}

void mCoBG_GetNorm_By2Vector(f32* a, f32* b, xyz_t* normal) {
    if (normal != NULL) {
        normal->x = a[1] * b[2] - a[2] * b[1];
        normal->y = a[2] * b[0] - a[0] * b[2];
        normal->z = a[0] * b[1] - a[1] * b[0];
    }
}

void mCoBG_GetNorm_By3Point(xyz_t* normal, f32* v0, f32* v1, f32* v2) {

    if (normal != NULL) {
        mCoBG_GetDeffVec(v0, v1, v2, B_80124150_jp, B_80124160_jp);
        mCoBG_GetNorm_By2Vector(B_80124150_jp, B_80124160_jp, normal);
    }
}

u32 mCoBG_SelectBiggerUnint(u32 a, u32 b) {
    if (a > b) {
        return a;
    }
    return b;
}

u32 mCoBG_SelectSmallerUnint(u32 a, u32 b) {
    if (a < b) {
        return a;
    }
    return b;
}

u32 mCoBG_GetMaxOffset(u32 a, u32 b, u32 c, u32 d, u32 e) {
    return mCoBG_SelectBiggerUnint(mCoBG_SelectBiggerUnint(mCoBG_SelectBiggerUnint(a, b),
                             mCoBG_SelectBiggerUnint(c, d)), e);
}

u32 mCoBG_GetMinOffset(u32 a, u32 b, u32 c, u32 d, u32 e) {
    return mCoBG_SelectSmallerUnint(mCoBG_SelectSmallerUnint(mCoBG_SelectSmallerUnint(a, b),
                             mCoBG_SelectSmallerUnint(c, d)), e);
}

s32 mCoBG_RangeCheckLinePoint(f32* start, f32* end, f32* point) {
    f32 normal01[2];

    normal01[0] = end[0] - start[0];
    normal01[1] = end[1] - start[1];
    if (mCoBG_GetPointInfoFrontLine(start, point, normal01)) {
        f32 normal10[2];

        normal10[0] = start[0] - end[0];
        normal10[1] = start[1] - end[1];
        if (mCoBG_GetPointInfoFrontLine(end, point, normal10)) {
            return TRUE;
        }
    }

    return FALSE;
}

void mCoBG_SetLinePos(f32* line, f32 x, f32 z) {
    line[0] = x;
    line[1] = z;
}

void mCoBG_PlusLinePos(f32* line, f32 x, f32 z) {
    line[0] += x;
    line[1] += z;
}

void mCoBG_PlusEqualPos(xyz_t* a, xyz_t* b) {
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

void mCoBG_PlussDirectOffset(xyz_t* ofs_wpos, xyz_t wpos, s32 direct) {
  if (ofs_wpos != NULL && direct >= 0 && direct < 8) {
    ofs_wpos->x = wpos.x + D_FLT_80103EB0_jp[direct].x;
    ofs_wpos->y = wpos.y + D_FLT_80103EB0_jp[direct].y;
    ofs_wpos->z = wpos.z + D_FLT_80103EB0_jp[direct].z;
  }
}

void mCoBG_SetXyz_t(xyz_t* pos, f32 x, f32 y, f32 z) {
    pos->x = x;
    pos->y = y;
    pos->z = z;
}

void mCoBG_SetXZ(f32* pos, f32 x, f32 z) {
    pos[0] = x;
    pos[1] = z;
}

void mCoBG_Wpos2Upos(xyz_t* relative, xyz_t pos, s32 ux, s32 uz) {
    relative->x = pos.x - (f32)ux * 40.0f - 20.0f;
    relative->z = pos.z - (f32)uz * 40.0f - 20.0f;
}

void mCoBG_Unit2UnitInfo_OutOfUnitPos(mCoBG_UnitInfo_c* unit_info, s32 ut_x, s32 ut_z) {
    u16* item_p;

    unit_info->ut_x = ut_x;
    unit_info->ut_z = ut_z;
    unit_info->collision = mFI_UtNum2UtCol(ut_x, ut_z);
    unit_info->base_height = func_8008907C_jp(ut_x, ut_z);
    unit_info->leftUp_offset = unit_info->collision->data.top_left * 10.0f + unit_info->base_height;
    unit_info->leftDown_offset = unit_info->collision->data.bot_left * 10.0f + unit_info->base_height;
    unit_info->rightDown_offset = unit_info->collision->data.bot_right * 10.0f + unit_info->base_height;
    unit_info->rightUp_offset = unit_info->collision->data.top_right * 10.0f + unit_info->base_height;
    unit_info->slate_flag = unit_info->collision->data.slate_flag;
    unit_info->attribute = unit_info->collision->data.unitAttribute;

    item_p = func_8008A410_jp(ut_x, ut_z);
    if (item_p != NULL) {
        unit_info->item = *item_p;
    } else {
        unit_info->item = 0;
    }
}

void mCoBG_Wpos2UnitInfo(mCoBG_UnitInfo_c* unit_info, xyz_t wpos) {
    s32 ut_x;
    s32 ut_z;
    xyz_t upos = D_80103F10_jp;

    mFI_Wpos2UtNum(&ut_x, &ut_z, wpos);
    mCoBG_Unit2UnitInfo_OutOfUnitPos(unit_info, ut_x, ut_z);
    mCoBG_Wpos2Upos(&upos, wpos, ut_x, ut_z);
    unit_info->unit_pos[0] = upos.x;
    unit_info->unit_pos[1] = upos.z;
}

void mCoBG_GetUnitArea(mCoBG_UnitInfo_c* unit_info, s16* unit_area) {
    f32* unit_pos = unit_info->unit_pos;
    if (unit_pos[0] < unit_pos[1]) {
        if (unit_pos[1] > -unit_pos[0]) {
            *unit_area = mCoBG_AREA_S;
        } else {
            *unit_area = mCoBG_AREA_W;
        }
    } else if (unit_pos[1] > -unit_pos[0]) {
        *unit_area = mCoBG_AREA_E;
    } else {
        *unit_area = mCoBG_AREA_N;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80068D10_jp.s")

void mCoBG_GetArea3Point(s16 area, f32* v0, f32* v1, f32* v2, mCoBG_unkStructUnion* col) {
  switch (area) {
    case mCoBG_AREA_N:
    {
      v0[1] = col->data.center * 10.0f;
      v1[0] = 20.0f;
      v1[1] = col->data.top_right * 10.0f;
      v1[2] = -20.0f;
      v2[0] = -20.0f;
      v2[1] = col->data.top_left * 10.0f; /* Native N64 corner order. */
      v2[2] = -20.0f;
      break;
    }

    case mCoBG_AREA_W:
    {
      v0[1] = col->data.center * 10.0f;
      v1[0] = -20.0f;
      v1[1] = col->data.top_left * 10.0f;
      v1[2] = -20.0f;
      v2[0] = -20.0f;
      v2[1] = col->data.bot_left * 10.0f;
      v2[2] = 20.0f;
      break;
    }

    case mCoBG_AREA_S:
    {
      v0[1] = col->data.center * 10.0f;
      v1[0] = -20.0f;
      v1[1] = col->data.bot_left * 10.0f;  /* Native N64 corner order. */
      v1[2] = 20.0f;
      v2[0] = 20.0f;
      v2[1] = col->data.bot_right * 10.0f;
      v2[2] = 20.0f;
      break;
    }

    case mCoBG_AREA_E:
    {
      v0[1] = col->data.center * 10.0f;
      v1[0] = 20.0f;
      v1[1] = col->data.bot_right * 10.0f;
      v1[2] = 20.0f;
      v2[0] = 20.0f;
      v2[1] = col->data.top_right * 10.0f;
      v2[2] = -20.0f;
      break;
    }
  }
}

void mCoBG_GetNormTriangle(xyz_t* norm, s_xyz* ground_angle, mCoBG_unkStructUnion* col, s16 area) {
    xyz_t v0 = D_80103F1C_jp;
    xyz_t v1 = D_80103F28_jp;
    xyz_t v2 = D_80103F34_jp;

    mCoBG_GetArea3Point(area, &v0.x, &v1.x, &v2.x, col);
    mCoBG_GetNorm_By3Point(norm, &v0.x, &v1.x, &v2.x);
    func_80068D10_jp(ground_angle, &v0.x, &v1.x, &v2.x, area);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80069354_jp.s")

/* Evaluate the ground plane at the unit-relative horizontal coordinates. */
f32 func_800694DC_jp(xyz_t* normal, mCoBG_UnitInfo_c* unit) {
    f32 distance = -(normal->y * (unit->collision->data.center * 10.0f));
    return (normal->x * unit->unit_pos[0] + unit->unit_pos[1] * normal->z + distance) / -normal->y;
}

void mCoBG_GetSpeedByWpos(f32* delta, Actor* actor) {
    delta[0] = actor->world.pos.x - actor->prevPos.x;
    delta[1] = actor->world.pos.z - actor->prevPos.z;
}

/* GameCube counterpart: mCoBG_CarryOutReverse. */
void func_80069580_jp(Actor* actor, xyz_t rev_pos, s16 type) {
    if (type == 0) {
        actor->world.pos.x += rev_pos.x;
        actor->world.pos.y += rev_pos.y;
        actor->world.pos.z += rev_pos.z;
    }
    if (actor->colCheck.colResult.unk5 >= mCoBG_ATTRIBUTE_WATER &&
        actor->colCheck.colResult.unk5 <= mCoBG_ATTRIBUTE_RIVER_NE) {
        xyz_t pos = actor->world.pos;
        f32 water_height = mCoBG_GetWaterHeight_File(pos, "../m_collision_bg.c", 1584);
        if (pos.y + B_FLT_80126CF8_jp.ground_dist <= water_height) {
            actor->colCheck.colResult.inWater = TRUE;
        }
    }
}

void mCoBG_InitRevpos(xyz_t* pos) {
    pos->x = 0.0f;
    pos->y = 0.0f;
    pos->z = 0.0f;
}

void mCoBG_MakeSizeUnitInfo(mCoBG_UnitInfo_c* unit_info, s32 ux, s32 uz, s16 size) {
    s32 x;
    s32 z;
    s32 start_z;
    s32 start_x;
    s32 end_x;
    s32 end_z;

    start_z = uz - (size >> 1);
    start_x = ux - (size >> 1);
    end_x = start_x + size;
    end_z = start_z + size;
    for (z = start_z; z < end_z; z++) {
        for (x = start_x; x < end_x; x++) {
            mCoBG_Unit2UnitInfo_OutOfUnitPos(unit_info, x, z);
            unit_info++;
        }
    }
}

void func_80069750_jp(f32* old, f32* current, Actor* actor) {
    old[0] = actor->prevPos.x;
    old[1] = actor->prevPos.z;
    current[0] = actor->world.pos.x;
    current[1] = actor->world.pos.z;
}

void func_80069778_jp(f32* dst_xz, f32* src_xz) {
    f32 zero = 0.0f;
    f32 x_bias = (src_xz[0] >= zero ? src_xz[0] : -src_xz[0]) /
        ((src_xz[0] >= zero ? src_xz[0] : -src_xz[0]) + (src_xz[1] >= zero ? src_xz[1] : -src_xz[1]));
    f32 z_bias = 1.0f - x_bias;

    if (src_xz[0] > zero) {
        dst_xz[0] -= 0.2f * x_bias;
    } else if (src_xz[0] < zero) {
        dst_xz[0] += 0.2f * x_bias;
    }

    if (src_xz[1] > zero) {
        dst_xz[1] -= 0.2f * z_bias;
    } else if (src_xz[1] < zero) {
        dst_xz[1] += 0.2f * z_bias;
    }
}



u32 mCoBG_SearchAttribute(xyz_t wpos, s32 direct, s8* cant_dig) {
    xyz_t next_ut;

    wpos.y = 0.0f;
    mCoBG_PlussDirectOffset(&next_ut, wpos, direct);
    return mCoBG_Wpos2Attribute(next_ut, cant_dig);
}

void mCoBG_RegistCollisionWallInfo(mCoBG_ActorInf_c* actor_inf, mCoBG_WallInfo* wall_info, mCoBG_WallHeight_c* wall_height, s16 angle_y, s16 atr) {
    s32 i;
    s32 count;

    if (wall_height != NULL) {
        actor_inf->wall_height = *wall_height;
    }

    count = 0;
    for (i = 0; i < 2; i++) {
        if (angle_y == wall_info[i].angleY) {
            count++;
        }
    }

    if (count == 0) {
        for (i = 0; i < 2; i++) {
            if (wall_info[i].angleY == 0xB6) {
                wall_info[i].angleY = angle_y;
                wall_info[i].type = atr;
                break;
            }
        }
    }
}

void mCoBG_UnitNoName2StartEnd(f32* start, f32* end, f32 ux, f32 uz, u8 wall_name, u8 check_type) {
    mCoBG_tab_c tab = D_80103D60_jp[check_type];

    switch (wall_name) {
        case mCoBG_WALL_UP:
            start[0] = ux * 40.0f - tab.t0;
            start[1] = uz * 40.0f;
            end[0] = start[0] + 40.0f + tab.t1;
            end[1] = start[1];
            break;
        case mCoBG_WALL_LEFT:
            start[0] = ux * 40.0f;
            start[1] = uz * 40.0f - tab.t0;
            end[0] = start[0];
            end[1] = start[1] + 40.0f + tab.t1;
            break;
        case mCoBG_WALL_DOWN:
            end[0] = ux * 40.0f - tab.t0;
            end[1] = (uz + 1) * 40.0f;
            start[0] = end[0] + 40.0f + tab.t1;
            start[1] = end[1];
            break;
        case mCoBG_WALL_RIGHT:
            start[0] = (ux + 1) * 40.0f;
            start[1] = uz * 40.0f - tab.t0;
            end[0] = start[0];
            end[1] = start[1] + 40.0f + tab.t1;
            break;
        case mCoBG_WALL_SLATE_UP:
            start[0] = ux * 40.0f - tab.t0;
            end[0] = start[0] + tab.t1 + 40.0f;
            start[1] = (uz + 1) * 40.0f + tab.t0;
            end[1] = start[1] - 40.0f - tab.t1;
            break;
        case mCoBG_WALL_SLATE_DOWN:
            start[0] = ux * 40.0f - tab.t0;
            end[0] = start[0] + tab.t1 + 40.0f;
            start[1] = uz * 40.0f - tab.t0;
            end[1] = start[1] + 40.0f + tab.t1;
            break;
    }
}

u8 mCoBG_SearchSlateDetail(mCoBG_unkStruct* col) {
    if (col->bot_right != col->top_left) {
        return mCoBG_WALL_SLATE_UP;
    } else if (col->top_right != col->bot_left) {
        return mCoBG_WALL_SLATE_DOWN;
    } else {
        return mCoBG_WALL_SLATE_UP;
    }
}

u8 mCoBG_SearchWallFlag(mCoBG_unit_vec_info_c* unit_vec, mCoBG_UnitInfo_c* ut_info0, mCoBG_UnitInfo_c* ut_info1, u8 wall_name) {
    switch (wall_name) {
        case mCoBG_WALL_UP:
            if (ut_info0->leftUp_offset != ut_info1->leftDown_offset || ut_info0->rightUp_offset != ut_info1->rightDown_offset) {
                if (ut_info1->leftDown_offset > ut_info0->leftUp_offset || ut_info1->rightDown_offset > ut_info0->rightUp_offset) {
                    mCoBG_SetXZ(unit_vec->normal, 0.0f, 1.0f);
                    unit_vec->normal_angle = 0;
                    return TRUE;
                } else {
                    mCoBG_SetXZ(unit_vec->normal, 0.0f, -1.0f);
                    unit_vec->normal_angle = -32768;
                    return TRUE;
                }
            }
            break;
        case mCoBG_WALL_LEFT:
            if (ut_info0->leftUp_offset != ut_info1->rightUp_offset || ut_info0->leftDown_offset != ut_info1->rightDown_offset) {
                if (ut_info1->rightUp_offset > ut_info0->leftUp_offset || ut_info1->rightDown_offset > ut_info0->leftDown_offset) {
                    mCoBG_SetXZ(unit_vec->normal, 1.0f, 0.0f);
                    unit_vec->normal_angle = 16384;
                    return TRUE;
                } else {
                    mCoBG_SetXZ(unit_vec->normal, -1.0f, 0.0f);
                    unit_vec->normal_angle = -16384;
                    return TRUE;
                }
            }
            break;
        case mCoBG_WALL_DOWN:
            if (ut_info0->leftDown_offset != ut_info1->leftUp_offset || ut_info0->rightDown_offset != ut_info1->rightUp_offset) {
                if (ut_info1->leftUp_offset > ut_info0->leftDown_offset || ut_info1->rightUp_offset > ut_info0->rightDown_offset) {
                    mCoBG_SetXZ(unit_vec->normal, 0.0f, -1.0f);
                    unit_vec->normal_angle = -32768;
                    return TRUE;
                } else {
                    mCoBG_SetXZ(unit_vec->normal, 0.0f, 1.0f);
                    unit_vec->normal_angle = 0;
                    return TRUE;
                }
            }
            break;
        case mCoBG_WALL_RIGHT:
            if (ut_info0->rightUp_offset != ut_info1->leftUp_offset || ut_info0->rightDown_offset != ut_info1->leftDown_offset) {
                if (ut_info1->leftUp_offset > ut_info0->leftDown_offset || ut_info1->rightUp_offset > ut_info0->rightDown_offset) {
                    mCoBG_SetXZ(unit_vec->normal, -1.0f, 0.0f);
                    unit_vec->normal_angle = -16384;
                    return TRUE;
                } else {
                    mCoBG_SetXZ(unit_vec->normal, 1.0f, 0.0f);
                    unit_vec->normal_angle = 16384;
                    return TRUE;
                }
            }
            break;
    }

    return FALSE;
}

void mCoBG_SetTopBtm(mCoBG_WallBounds_c* bounds, f32 start_top, f32 end_top,
                    f32 start_btm, f32 end_btm) {
    bounds->start_top = start_top;
    bounds->end_top = end_top;
    bounds->start_btm = start_btm;
    bounds->end_btm = end_btm;
}

void mCoBG_GetUnitVecInf_SlatingWall(mCoBG_unit_vec_info_c* unit_vec, mCoBG_UnitInfo_c* unit_info, u8 name, u8 check_type) {
    f32 ux = unit_info->ut_x;
    f32 uz = unit_info->ut_z;
    f32* start = unit_vec->start;
    f32* end = unit_vec->end;
    f32* normal = unit_vec->normal;
    mCoBG_WallBounds_c* bounds = &unit_vec->wall_bounds;

    unit_vec->wall_name = name;
    switch (name) {
        case mCoBG_WALL_SLATE_UP:
            mCoBG_UnitNoName2StartEnd(start, end, ux, uz, mCoBG_WALL_SLATE_UP, check_type);
            if (unit_info->leftUp_offset > unit_info->rightDown_offset) {
                mCoBG_SetXZ(normal, 0.7071067691f, 0.7071067691f);
                unit_vec->normal_angle = 8192;
                mCoBG_SetTopBtm(bounds, unit_info->leftUp_offset, unit_info->leftUp_offset, unit_info->rightDown_offset, unit_info->rightDown_offset);
            } else {
                mCoBG_SetXZ(normal, -0.7071067691f, -0.7071067691f);
                unit_vec->normal_angle = -24576;
                mCoBG_SetTopBtm(bounds, unit_info->rightDown_offset, unit_info->rightDown_offset, unit_info->leftUp_offset, unit_info->leftUp_offset);
            }
            break;
        case mCoBG_WALL_SLATE_DOWN:
            mCoBG_UnitNoName2StartEnd(start, end, ux, uz, mCoBG_WALL_SLATE_DOWN, check_type);
            if (unit_info->leftDown_offset > unit_info->rightUp_offset) {
                mCoBG_SetXZ(normal, 0.7071067691f, -0.7071067691f);
                unit_vec->normal_angle = 24576;
                mCoBG_SetTopBtm(bounds, unit_info->leftDown_offset, unit_info->leftDown_offset, unit_info->rightUp_offset, unit_info->rightUp_offset);
            } else {
                mCoBG_SetXZ(normal, -0.7071067691f, 0.7071067691f);
                unit_vec->normal_angle = -8192;
                mCoBG_SetTopBtm(bounds, unit_info->rightUp_offset, unit_info->rightUp_offset, unit_info->leftDown_offset, unit_info->leftDown_offset);
            }
            break;
    }
}

void mCoBG_JudgeTopAndSet(f32* high, f32* low, f32 a, f32 b) {
    if (a >= b) {
        *high = a;
        *low = b;
    } else {
        *high = b;
        *low = a;
    }
}

void mCoBG_UtInf2NormalWallVector(mCoBG_vec_info_c* vec_info, mCoBG_UnitInfo_c* unit_info0, mCoBG_UnitInfo_c* unit_info1, s16 wall_name, u8 check_type) {
    f32 ux = unit_info0->ut_x;
    f32 uz = unit_info0->ut_z;
    s32 count = vec_info->unit_count;
    mCoBG_unit_vec_info_c* unit_vec = &vec_info->unit[count];
    mCoBG_WallBounds_c* bounds = &unit_vec->wall_bounds;
    f32* start = unit_vec->start;
    f32* end = unit_vec->end;

    unit_vec->regist_p = NULL;
    unit_vec->atr_wall = FALSE;

    switch (wall_name) {
        case mCoBG_WALL_UP:
            if (mCoBG_SearchWallFlag(unit_vec, unit_info0, unit_info1, mCoBG_WALL_UP)) {
                // @BUG - isn't this missing?
                // unit_vec->wall_name = mCoBG_WALL_UP;
                mCoBG_UnitNoName2StartEnd(start, end, ux, uz, mCoBG_WALL_UP, check_type);
                mCoBG_JudgeTopAndSet(&bounds->start_top, &bounds->start_btm, unit_info0->leftUp_offset, unit_info1->leftDown_offset);
                mCoBG_JudgeTopAndSet(&bounds->end_top, &bounds->end_btm, unit_info0->rightUp_offset, unit_info1->rightDown_offset);
                unit_vec->regist_p = NULL;
                unit_vec->atr_wall = FALSE;
                vec_info->unit_count++;
            }
            break;
        case mCoBG_WALL_LEFT:
            if (mCoBG_SearchWallFlag(unit_vec, unit_info0, unit_info1, mCoBG_WALL_LEFT)) {
                unit_vec->wall_name = mCoBG_WALL_LEFT;
                mCoBG_UnitNoName2StartEnd(start, end, ux, uz, mCoBG_WALL_LEFT, check_type);
                mCoBG_JudgeTopAndSet(&bounds->start_top, &bounds->start_btm, unit_info0->leftUp_offset, unit_info1->rightUp_offset);
                mCoBG_JudgeTopAndSet(&bounds->end_top, &bounds->end_btm, unit_info0->leftDown_offset, unit_info1->rightDown_offset);
                unit_vec->regist_p = NULL;
                unit_vec->atr_wall = FALSE;
                vec_info->unit_count++;
            }
            break;
        case mCoBG_WALL_DOWN:
            if (mCoBG_SearchWallFlag(unit_vec, unit_info0, unit_info1, mCoBG_WALL_DOWN)) {
                unit_vec->wall_name = mCoBG_WALL_DOWN;
                mCoBG_UnitNoName2StartEnd(start, end, ux, uz, mCoBG_WALL_DOWN, check_type);
                mCoBG_JudgeTopAndSet(&bounds->start_top, &bounds->start_btm, unit_info0->leftDown_offset, unit_info1->leftUp_offset);
                mCoBG_JudgeTopAndSet(&bounds->end_top, &bounds->end_btm, unit_info0->rightDown_offset, unit_info1->rightUp_offset);
                unit_vec->regist_p = NULL;
                unit_vec->atr_wall = FALSE;
                vec_info->unit_count++;
            }
            break;
        case mCoBG_WALL_RIGHT:
            if (mCoBG_SearchWallFlag(unit_vec, unit_info0, unit_info1, mCoBG_WALL_RIGHT)) {
                unit_vec->wall_name = mCoBG_WALL_RIGHT;
                mCoBG_UnitNoName2StartEnd(start, end, ux, uz, mCoBG_WALL_RIGHT, check_type);
                mCoBG_JudgeTopAndSet(&bounds->start_top, &bounds->start_btm, unit_info0->rightUp_offset, unit_info1->leftUp_offset);
                mCoBG_JudgeTopAndSet(&bounds->end_top, &bounds->end_btm, unit_info0->rightDown_offset, unit_info1->leftDown_offset);
                unit_vec->regist_p = NULL;
                unit_vec->atr_wall = FALSE;
                vec_info->unit_count++;
            }
            break;
    }
}

void mCoBG_UtInf2NormalSlateWallVector(mCoBG_vec_info_c* vec_info, mCoBG_UnitInfo_c* ut_info0, mCoBG_UnitInfo_c* ut_info1, s16 wall_name, u8 check_type) {
    mCoBG_UnitInfo_c tmp_ut_info;

    if (ut_info0->slate_flag == FALSE && ut_info1->slate_flag == TRUE) {
        u8 slateDir = mCoBG_SearchSlateDetail(&ut_info1->collision->data);

        tmp_ut_info = *ut_info1;
        switch (wall_name) {
            case mCoBG_WALL_UP:
                if (slateDir == mCoBG_WALL_SLATE_UP) {
                    tmp_ut_info.leftDown_offset = tmp_ut_info.rightDown_offset;
                } else {
                    tmp_ut_info.rightDown_offset = tmp_ut_info.leftDown_offset;
                }
                break;
            case mCoBG_WALL_LEFT:
                if (slateDir == mCoBG_WALL_SLATE_UP) {
                    tmp_ut_info.rightUp_offset = tmp_ut_info.rightDown_offset;
                } else {
                    tmp_ut_info.rightDown_offset = tmp_ut_info.rightUp_offset;
                }
                break;
            case mCoBG_WALL_DOWN:
                if (slateDir == mCoBG_WALL_SLATE_UP) {
                    tmp_ut_info.rightUp_offset = tmp_ut_info.leftUp_offset;
                } else {
                    tmp_ut_info.leftUp_offset = tmp_ut_info.rightUp_offset;
                }
                break;
            case mCoBG_WALL_RIGHT:
                if (slateDir == mCoBG_WALL_SLATE_UP) {
                    tmp_ut_info.leftDown_offset = tmp_ut_info.leftUp_offset;
                } else {
                    tmp_ut_info.leftUp_offset = tmp_ut_info.leftDown_offset;
                }
                break;
        }

        mCoBG_UtInf2NormalWallVector(vec_info, ut_info0, &tmp_ut_info, wall_name, check_type);
    } else if (ut_info0->slate_flag == TRUE && ut_info1->slate_flag == FALSE) {
        u8 slateDir = mCoBG_SearchSlateDetail(&ut_info0->collision->data);

        tmp_ut_info = *ut_info0;
        switch (wall_name) {
            case mCoBG_WALL_UP:
                if (slateDir == mCoBG_WALL_SLATE_UP) {
                    tmp_ut_info.rightUp_offset = tmp_ut_info.leftUp_offset;
                } else {
                    tmp_ut_info.leftUp_offset = tmp_ut_info.rightUp_offset;
                }
                break;
            case mCoBG_WALL_LEFT:
                if (slateDir == mCoBG_WALL_SLATE_UP) {
                    tmp_ut_info.leftDown_offset = tmp_ut_info.leftUp_offset;
                } else {
                    tmp_ut_info.leftUp_offset = tmp_ut_info.leftDown_offset;
                }
                break;
            case mCoBG_WALL_DOWN:
            if (slateDir == mCoBG_WALL_SLATE_UP) {
                    tmp_ut_info.leftDown_offset = tmp_ut_info.rightDown_offset;
                } else {
                    tmp_ut_info.rightDown_offset = tmp_ut_info.leftDown_offset;
                }
                break;
            case mCoBG_WALL_RIGHT:
                if (slateDir == mCoBG_WALL_SLATE_UP) {
                    tmp_ut_info.rightDown_offset = tmp_ut_info.rightUp_offset;
                } else {
                    tmp_ut_info.rightUp_offset = tmp_ut_info.rightDown_offset;
                }
                break;
        }

        mCoBG_UtInf2NormalWallVector(vec_info, &tmp_ut_info, ut_info1, wall_name, check_type);
    }
}

void mCoBG_RegistNormalWallVector_AttributeOn(mCoBG_vec_info_c* vec_info, mCoBG_UnitInfo_c* ut0, mCoBG_UnitInfo_c* ut1, s16 wall_name, u8 check_type) {
    if (vec_info->unit_count < 128) {
        u32 proc = (ut0->slate_flag | ut1->slate_flag) & 1;
        D_80103F9C_jp[proc](vec_info, ut0, ut1, wall_name, check_type);
    }
}

void mCoBG_UnitInf2NormalVector(mCoBG_vec_info_c* vec_info, mCoBG_UnitInfo_c* ut0, mCoBG_UnitInfo_c* ut1, s16 wall_name, u8 check_type) {
    u32 proc = (ut0->slate_flag | ut1->slate_flag) & 1;
    D_80103FA4_jp[proc](vec_info, ut0, ut1, wall_name, check_type);
}

void mCoBG_RegistNormalWallVector_AttributeOff(mCoBG_vec_info_c* vec_info, mCoBG_UnitInfo_c* ut_info0, mCoBG_UnitInfo_c* ut_info1, s16 wall_name, u8 check_type, s16 old_in_water) {
    if (vec_info->unit_count < 128) {
        if (old_in_water) {
            if (ut_info0->attribute == mCoBG_ATTRIBUTE_WOOD && ut_info1->attribute >= mCoBG_ATTRIBUTE_BRIDGE_NW && ut_info1->attribute <= mCoBG_ATTRIBUTE_BRIDGE_S) {
                mCoBG_UnitInfo_c tmp_ut_info = *ut_info1;
                f32 min_h = MIN(MIN(tmp_ut_info.leftDown_offset, tmp_ut_info.leftUp_offset), MIN(tmp_ut_info.rightDown_offset, tmp_ut_info.rightUp_offset));

                tmp_ut_info.slate_flag = FALSE;
                tmp_ut_info.leftDown_offset = min_h;
                tmp_ut_info.leftUp_offset = min_h;
                tmp_ut_info.rightDown_offset = min_h;
                tmp_ut_info.rightUp_offset = min_h;
                mCoBG_UnitInf2NormalVector(vec_info, ut_info0, &tmp_ut_info, wall_name, check_type);
            } else if (ut_info1->attribute == mCoBG_ATTRIBUTE_WOOD && ut_info0->attribute >= mCoBG_ATTRIBUTE_BRIDGE_NW && ut_info0->attribute <= mCoBG_ATTRIBUTE_BRIDGE_S) {
                mCoBG_UnitInfo_c tmp_ut_info = *ut_info0;
                f32 min_h = MIN(MIN(tmp_ut_info.leftDown_offset, tmp_ut_info.leftUp_offset), MIN(tmp_ut_info.rightDown_offset, tmp_ut_info.rightUp_offset));

                tmp_ut_info.slate_flag = FALSE;
                tmp_ut_info.leftDown_offset = min_h;
                tmp_ut_info.leftUp_offset = min_h;
                tmp_ut_info.rightDown_offset = min_h;
                tmp_ut_info.rightUp_offset = min_h;
                mCoBG_UnitInf2NormalVector(vec_info, &tmp_ut_info, ut_info1, wall_name, check_type);
            } else if (!(ut_info0->attribute >= mCoBG_ATTRIBUTE_BRIDGE_NW && ut_info0->attribute <= mCoBG_ATTRIBUTE_BRIDGE_S) && !(ut_info1->attribute >= mCoBG_ATTRIBUTE_BRIDGE_NW && ut_info1->attribute <= mCoBG_ATTRIBUTE_BRIDGE_S)) {
                mCoBG_UnitInf2NormalVector(vec_info, ut_info0, ut_info1, wall_name, check_type);
            }
        } else {
            mCoBG_UnitInf2NormalVector(vec_info, ut_info0, ut_info1, wall_name, check_type);
        }
    }
}

void mCoBG_RegistSlatingWallVector_AttributeOn_NoSlate(mCoBG_vec_info_c* vec_info UNUSED, mCoBG_UnitInfo_c* ut_info UNUSED, u8 check_type UNUSED, s16 old_in_water UNUSED) {
    // No slating wall vector is registered for a non-slating unit.
}

void mCoBG_RegistSlatingWallVector_AttributeOn_Slate(mCoBG_vec_info_c* vec_info, mCoBG_UnitInfo_c* ut_info, u8 check_type, s16 old_in_water UNUSED) {
    if (vec_info->unit_count < 128) {
        mCoBG_unit_vec_info_c* unit_vec = vec_info->unit;
        s32* unit_count_p = &vec_info->unit_count;

        unit_vec[*unit_count_p].wall_name = mCoBG_SearchSlateDetail(&ut_info->collision->data);
        mCoBG_GetUnitVecInf_SlatingWall(&unit_vec[*unit_count_p], ut_info, unit_vec[*unit_count_p].wall_name, check_type);
        unit_vec[0].regist_p = NULL; // @BUG: ??? shouldn't this be unit_vec->regist_p = NULL;
        (*unit_count_p)++;
    }
}

void mCoBG_RegistSlatingWallVector_AttributeOn(mCoBG_vec_info_c* vec_info, mCoBG_UnitInfo_c* ut, u8 check_type, s16 old_in_water) {
    D_80103FAC_jp[ut->slate_flag & 1](vec_info, ut, check_type, old_in_water);
}

void mCoBG_RegistSlatingWallVector_AttributeOff_Slate_NoOldInWater(mCoBG_unit_vec_info_c* unit_vec, mCoBG_UnitInfo_c* ut, s32* count, u8 check_type) {
    unit_vec->wall_name = mCoBG_SearchSlateDetail(&ut->collision->data);
    mCoBG_GetUnitVecInf_SlatingWall(unit_vec, ut, unit_vec->wall_name, check_type);
    unit_vec->regist_p = NULL;
    (*count)++;
}

void mCoBG_RegistSlatingWallVector_AttributeOff_Slate_OldInWater(mCoBG_unit_vec_info_c* unit_vec, mCoBG_UnitInfo_c* ut_info, s32* unit_count_p, u8 check_type) {
    if (ut_info->attribute >= mCoBG_ATTRIBUTE_BRIDGE_NW && ut_info->attribute < mCoBG_ATTRIBUTE_BRIDGE_S+1) {
        return;
    }

    unit_vec->wall_name = mCoBG_SearchSlateDetail(&ut_info->collision->data);
    mCoBG_GetUnitVecInf_SlatingWall(unit_vec, ut_info, unit_vec->wall_name, check_type);
    unit_vec->regist_p = NULL;
    (*unit_count_p)++;
}

void mCoBG_RegistSlatingWallVector_AttributeOff_Slate(mCoBG_vec_info_c* vec_info, mCoBG_UnitInfo_c* ut_info, u8 check_type, s16 old_in_water) {
    mCoBG_unit_vec_info_c* all_unit_vec = vec_info->unit;
    s32* unit_count_p = &vec_info->unit_count;
    mCoBG_unit_vec_info_c* unit_vec = &all_unit_vec[*unit_count_p];

    if (*unit_count_p < 128) {
        (*D_80103FB4_jp[old_in_water & 1])(unit_vec, ut_info, unit_count_p, check_type);
    }
}

void mCoBG_RegistSlatingWallVector_AttributeOff_NoSlate(mCoBG_vec_info_c* vec_info UNUSED, mCoBG_UnitInfo_c* ut_info UNUSED, u8 check_type UNUSED, s16 old_in_water UNUSED) {
    // No slating wall vector is registered for a non-slating unit.
}

void mCoBG_RegistSlatingWallVector_AttributeOff(mCoBG_vec_info_c* vec_info, mCoBG_UnitInfo_c* ut, u8 check_type, s16 old_in_water) {
    D_80103FBC_jp[ut->slate_flag & 1](vec_info, ut, check_type, old_in_water);
}

u8* func_8006AD58_jp(s32 count) {
    u8* info;
    switch (count) {
        case 3: info = D_80103F40_jp; break;
        case 5: info = D_80103F4C_jp; break;
        case 7: info = D_80103F68_jp; break;
        default: info = D_80103F40_jp; break;
    }
    return info;
}

void mCoBG_MakeForbidVectorData(mCoBG_vec_info_c* vec_info, mCoBG_UnitInfo_c* ut_info, u8 check_type) {
    u8 attribute = ut_info->attribute;
    s32* unit_count_p = &vec_info->unit_count;
    mCoBG_unit_vec_info_c* unit_vec = &vec_info->unit[*unit_count_p];
    f32 ux = ut_info->ut_x;
    f32 uz = ut_info->ut_z;
    s32 forbid_idx_idx = attribute - mCoBG_ATTRIBUTE_BRIDGE_NW;
    s32 i;

    for (i = 0; i < 2; i++) {
        s16* data = D_80103E04_jp[forbid_idx_idx];
        s16 idx = data[i];

        if (idx != -1) {
            mCoBG_forbid_vec_data_c* forbid_data = &D_80103D84_jp[idx];

            unit_vec->normal[0] = forbid_data->norm[0];
            unit_vec->normal[1] = forbid_data->norm[1];
            unit_vec->normal_angle = forbid_data->norm_angle;
            unit_vec->wall_name = forbid_data->wall_name;
            mCoBG_UnitNoName2StartEnd(unit_vec->start, unit_vec->end, ux, uz, unit_vec->wall_name, check_type);
            unit_vec->atr_wall = TRUE;
            unit_vec->regist_p = NULL;
            unit_vec++;
            (*unit_count_p)++;
        }
    }
}

void mCoBG_MakeForbidAttrVector_DUMMY(mCoBG_vec_info_c* vec_info UNUSED, mCoBG_UnitInfo_c* ut_info UNUSED, u8 check_type UNUSED) {
    // No forbidden attribute vector is needed for this check mode.
}

void mCoBG_MakeForbidAttrVector(mCoBG_vec_info_c* vec_info, mCoBG_UnitInfo_c* ut, u8 check_type) {
    u32 attr = ut->attribute;
    if (attr >= mCoBG_ATTRIBUTE_BRIDGE_NW && attr < mCoBG_ATTRIBUTE_63) {
        mCoBG_MakeForbidVectorData(vec_info, ut, check_type);
    }
}

void mCoBG_MakeUnitVector(mCoBG_vec_info_c* vec_info, mCoBG_UnitInfo_c* ut_info, s16 ut_count, u8 check_type, s16 attr_wall, s16 old_on_ground, s16 old_in_water) {
    s32 unit;
    s32 ut_count2 = SQ(ut_count);
    u8* make_info_p;
    s32 forbid_proc = (old_on_ground & attr_wall) & 1;
    mCoBG_UnitInfo_c* ut_info_p = ut_info;

    vec_info->unit_count = 0;
    make_info_p = func_8006AD58_jp(ut_count);

    for (unit = 0; unit < ut_count2; unit++) {

        (*D_80103FCC_jp[attr_wall])(vec_info, ut_info_p, check_type, old_in_water);
        if (make_info_p[0] & 1) {
            (*D_80103FC4_jp[attr_wall])(vec_info, ut_info_p, &ut_info[unit - ut_count], mCoBG_WALL_UP, check_type, old_in_water);
        }

        if (make_info_p[0] & 2) {
            (*D_80103FC4_jp[attr_wall])(vec_info, ut_info_p, &ut_info[unit - 1], mCoBG_WALL_LEFT, check_type, old_in_water);
        }

        if (make_info_p[0] & 4) {
            (*D_80103FC4_jp[attr_wall])(vec_info, ut_info_p, &ut_info[unit + ut_count], mCoBG_WALL_DOWN, check_type, old_in_water);
        }

        if (make_info_p[0] & 8) {
            (*D_80103FC4_jp[attr_wall])(vec_info, ut_info_p, &ut_info[unit + 1], mCoBG_WALL_RIGHT, check_type, old_in_water);
        }

        (*D_80103FD4_jp[forbid_proc])(vec_info, ut_info_p, check_type);
        make_info_p++;
        ut_info_p++;
    }
}

s32 mCoBG_CircleDefenceWallIdx(s32 dx, s32 dz, s16* normal0_p, f32* normal0, u8* wall_name0_p, s16* normal1_p, f32* normal1, u8* wall_name1_p) {
    s32 i;
    mCoBG_defence_wall_info_c* defence_p = D_80103FDC_jp;

    for (i = 0; i < ARRAY_COUNT(D_80103FDC_jp); i++) {
        if (dx == defence_p->dx && dz == defence_p->dz) {
            *normal0_p = defence_p->normal_angle0;
            normal0[0] = defence_p->normal0[0];
            normal0[1] = defence_p->normal0[1];
            *wall_name0_p = defence_p->wall_name0;

            *normal1_p = defence_p->normal_angle1;
            normal1[0] = defence_p->normal1[0];
            normal1[1] = defence_p->normal1[1];
            *wall_name1_p = defence_p->wall_name1;

            return i;
        }

        defence_p++;
    }

    return -1;
}

void mCoBG_MakeCircleDefenceWall(mCoBG_ActorInf_c* actor_info, s16 attr_wall) {
    if (attr_wall && actor_info->old_on_ground) {
        mCoBG_column_c* col0;
        mCoBG_column_c* col1;
        s32 col_count = B_801250E0_jp.col_count;
        mCoBG_unit_vec_info_c* all_unit_vec = B_801250E0_jp.unit;
        s32* unit_count_p = &B_801250E0_jp.unit_count;
        mCoBG_unit_vec_info_c* unit_vec;
        s32 i0;
        s32 i1;
        // These two unused declarations also occur in the GC reference.
        // Removing or using them changes the original target frame; revisit with native context.
        s32 dx UNUSED;
        s32 dz UNUSED;
        s16 normal_angle0;
        s16 normal_angle1;
        f32 normal0[2];
        f32 normal1[2];
        u8 wall_name0;
        u8 wall_name1;

        col0 = B_801250E0_jp.column;
        for (i0 = 0; i0 < col_count; i0++) {
            col1 = B_801250E0_jp.column;
            for (i1 = 0; i1 < col_count; i1++) {
                if (i0 != i1 && mCoBG_CircleDefenceWallIdx(col0->ux - col1->ux, col0->uz - col1->uz, &normal_angle0, normal0, &wall_name0, &normal_angle1, normal1, &wall_name1) != -1) {
                    if (*unit_count_p < 128) {
                        unit_vec = &all_unit_vec[*unit_count_p];

                        unit_vec->start[0] = col0->pos.x;
                        unit_vec->start[1] = col0->pos.z;
                        unit_vec->end[0] = col1->pos.x;
                        unit_vec->end[1] = col1->pos.z;
                        unit_vec->normal[0] = normal0[0];
                        unit_vec->normal[1] = normal0[1];
                        unit_vec->normal_angle = normal_angle0;
                        unit_vec->regist_p = NULL;
                        unit_vec->atr_wall = TRUE;
                        unit_vec->wall_name = wall_name0;
                        (*unit_count_p)++;
                    }

                    if (*unit_count_p < 128) {
                        unit_vec = &all_unit_vec[*unit_count_p];

                        unit_vec->start[0] = col0->pos.x;
                        unit_vec->start[1] = col0->pos.z;
                        unit_vec->end[0] = col1->pos.x;
                        unit_vec->end[1] = col1->pos.z;
                        unit_vec->normal[0] = normal1[0];
                        unit_vec->normal[1] = normal1[1];
                        unit_vec->normal_angle = normal_angle1;
                        unit_vec->regist_p = NULL;
                        unit_vec->atr_wall = TRUE;
                        unit_vec->wall_name = wall_name1;
                        (*unit_count_p)++;
                    }
                }

                col1++;
            }

            col0++;
        }
    }
}

s32 mCoBG_JudgeMoveBgGroundCheck(f32* point, f32* goal, f32 dist) {
    f32 delta[2];

    delta[0] = ABS(point[0] - goal[0]);
    delta[1] = ABS(point[1] - goal[1]);
    if (delta[0] < dist && delta[1] < dist) {
        return TRUE;
    }

    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006B664_jp.s")

void mCoBG_InitMoveBgContact(mCoBG_bg_contact_c* contact) {
    bzero(contact, sizeof(mCoBG_bg_contact_c));
    bzero(&B_801250E0_jp, sizeof(B_801250E0_jp));
    bzero(&B_FLT_80126CF8_jp, sizeof(B_FLT_80126CF8_jp));
    bzero(&B_80126D60_jp, sizeof(B_80126D60_jp));
}

s32 mCoBG_RegistMoveBg(s8* registration, xyz_t* wpos, xyz_t* old_wpos, s16* angleY, f32 height, f32* size, s32 scale_percent, s32 contact, s32 base_ofs, s32 type, s32 attribute, f32 check_dist) {
    mCoBG_mBgMgr_c* mgr = &B_80126D60_jp;
    mCoBG_bg_regist_c** slots = mgr->regist_p;
    s32 i;

    if (mgr->count < 64) {
        for (i = 0; i < 64; i++) {
            if (slots[i] == NULL) {
                slots[i] = (mCoBG_bg_regist_c*)registration;

                if (type == 6) {
                    slots[i]->bg_size = (mCoBG_bg_size_c*)size;
                } else {
                    slots[i]->bg_size = D_8010415C_jp[type];
                }

                slots[i]->height = height;
                slots[i]->base_ofs = (xyz_t*)base_ofs;
                slots[i]->contact = (mCoBG_bg_contact_c*)contact;
                slots[i]->wpos = wpos;
                slots[i]->last_wpos = old_wpos;
                slots[i]->angle_y = angleY;
                slots[i]->attribute = attribute;
                slots[i]->active_dist = check_dist;
                slots[i]->scale_percent = (f32*)scale_percent;

                if (slots[i]->contact != NULL) {
                    bzero(slots[i]->contact,
                          sizeof(mCoBG_bg_contact_c));
                }

                mgr->count++;
                return i;
            }
        }
    }

    return -1;
}

mCoBG_bg_regist_c* mCoBG_Idx2RegistPointer(s32 index) {
    mCoBG_mBgMgr_c* mgr = &B_80126D60_jp;
    mCoBG_bg_regist_c** slots = mgr->regist_p;
    if (mgr->count != 0 && index >= 0 && index < 64) {
        return slots[index];
    }
    return NULL;
}

void mCoBG_CrossOffMoveBg(s32 move_bg_idx) {
    mCoBG_mBgMgr_c* mgr = &B_80126D60_jp;
    mCoBG_bg_regist_c** slots = mgr->regist_p;

    if (move_bg_idx > -1 && move_bg_idx < 64 &&
        mgr->count != 0 && move_bg_idx < 64) {
        if (slots[move_bg_idx] != NULL) {
            bzero(slots[move_bg_idx], sizeof(mCoBG_bg_regist_c));
            slots[move_bg_idx] = NULL;
            mgr->count--;
        }
    }
}

void mCoBG_InitMoveBgData(void) {
    mCoBG_mBgMgr_c* mgr = &B_80126D60_jp;
    mCoBG_bg_regist_c** slots = mgr->regist_p;
    s32 i;
    mgr->count = 0;
    for (i = 0; i < 64; i++) {
        slots[i] = NULL;
    }
}

void mCoBG_SetBaseOffset(f32* start, f32* end, xyz_t* base_ofs) {
    if (base_ofs != NULL) {
        mCoBG_PlusLinePos(start, base_ofs->x, base_ofs->z);
        mCoBG_PlusLinePos(end, base_ofs->x, base_ofs->z);
    }
}

void mCoBG_MakeCommonData(mCoBG_unit_vec_info_c* unit_vec, mCoBG_bg_regist_c* regist) {
    unit_vec->regist_p = regist;
    unit_vec->atr_wall = FALSE;
}

void mCoBG_GetNorm(f32* normal, s32 direct) {
    f32* np = D_80104194_jp[direct];
    normal[0] = np[0];
    normal[1] = np[1];
}

void mCoBG_SetMoveBgHeightInf(mCoBG_WallBounds_c* bounds, xyz_t* pos, f32 height) {
    bounds->start_top = pos->y + height;
    bounds->start_btm = pos->y;
    bounds->end_top = bounds->start_top;
    bounds->end_btm = pos->y;
}

void mCoBG_SetMoveBgContactSide(mCoBG_bg_regist_c* regist, Actor* actor, s16 angle) {
    mCoBG_bg_contact_c* contact = regist->contact;
    if (contact != NULL) {
        mCoBG_side_contact_c* side_contact = contact->side_contact;
        s32* count = &contact->side_count;
        if (*count < 5) {
            side_contact[*count].name = actor->name;
            side_contact[*count].angle = angle;
            (*count)++;
        }
    }
}

void mCoBG_SetMoveBgContactOn(mCoBG_bg_regist_c* regist, Actor* actor) {
    mCoBG_bg_contact_c* contact = regist->contact;
    if (contact != NULL) {
        mCoBG_on_contact_info_c* info = &contact->on_contact;
        mCoBG_on_contact_c* on_contact = info->contact;
        s32* count = &info->count;
        if (*count < 5) {
            on_contact[*count].name = actor->name;
            (*count)++;
        }
    }
}

void func_8006BD00_jp(xyz_t* rev,
                      mCoBG_ActorInf_c* actorInfo,
                      Actor* actor,
                      mCoBG_CheckResult* result,
                      s_xyz* angle) {
    f32 height = -500.0f;
    f32 dist = actorInfo->ground_dist;
    xyz_t pos;
    s32 index;

    pos.x = actor->world.pos.x + rev->x;
    pos.y = 0.0f;
    pos.z = actor->world.pos.z + rev->z;

    index = func_8006B664_jp(&height, &pos);

    if (index != -1 &&
        actor->world.pos.y + dist + rev->y <= height) {
        mCoBG_bg_regist_c* regist =
            mCoBG_Idx2RegistPointer(index);

        if (regist != NULL) {
            extern s_xyz D_801041A4_jp;
            s_xyz angle0 = D_801041A4_jp;

            rev->y = (height - dist) - actor->world.pos.y;
            *angle = angle0;

            result->onGround = TRUE;
            result->unk6 = TRUE;
            result->unk5 = regist->attribute;

            actor->shape.unk_28 = index;
            actor->velocity.y = 0.0f;

            mCoBG_SetMoveBgContactOn(regist, actor);
        }
    }
}

void mCoBG_RotateMoveBgCollisionData(mCoBG_unit_vec_info_c* unit_vec, f32 rad) {
    f32* normal = unit_vec->normal;
    f32* start = unit_vec->start;
    f32* end = unit_vec->end;

    if (ABS((57.29577637f * rad)) >= 0.05f) {
        mCoBG_RotateY(normal, rad);
        mCoBG_RotateY(start, rad);
        mCoBG_RotateY(end, rad);
    }
}

void mCoBG_SizeData2CollisionData(mCoBG_bg_regist_c* regist, mCoBG_vec_info_c* vec_info, u8 check_type,
                                         s32 move_bg_idx UNUSED) {
    s32* unit_count_p;
    mCoBG_unit_vec_info_c* unit_vec;
    xyz_t pos;
    f32* start;
    f32* end;
    f32* normal;
    mCoBG_WallBounds_c* bounds;
    mCoBG_unit_vec_info_c* ut_vec_p;
    s16 angleY;
    f32 angleY_rad;
    f32 height;
    xyz_t* base_ofs;
    mCoBG_bg_size_c* size;
    mCoBG_tab_c tab_data;
    f32 rate;

    unit_count_p = &vec_info->unit_count;
    unit_vec = vec_info->unit;
    pos = *regist->wpos;
    angleY = *regist->angle_y;
    angleY_rad = ((f32)angleY * 0.0000958738f);
    height = regist->height;
    base_ofs = regist->base_ofs;
    size = regist->bg_size;
    tab_data = D_80103D60_jp[check_type];
    rate = 1.0f;

    if (regist->scale_percent != NULL) {
        rate = *regist->scale_percent;
    }

    if (*unit_count_p < 128) {
        ut_vec_p = &unit_vec[*unit_count_p];
        start = ut_vec_p->start;
        end = ut_vec_p->end;
        normal = ut_vec_p->normal;
        bounds = &ut_vec_p->wall_bounds;

        mCoBG_SetLinePos(start, -(size->left_size * rate) - tab_data.t0, -(size->up_size * rate));
        mCoBG_SetLinePos(end, (size->right_size * rate) + tab_data.t0, -(size->up_size * rate));
        mCoBG_SetBaseOffset(start, end, base_ofs);
        mCoBG_SetMoveBgHeightInf(bounds, &pos, height);
        mCoBG_GetNorm(normal, 0);
        ut_vec_p->wall_name = mCoBG_WALL_UP;
        ut_vec_p->normal_angle = -32768;
        mCoBG_MakeCommonData(ut_vec_p, regist);
        mCoBG_RotateMoveBgCollisionData(ut_vec_p, angleY_rad);
        ut_vec_p->normal_angle += angleY;
        mCoBG_PlusLinePos(start, pos.x, pos.z);
        mCoBG_PlusLinePos(end, pos.x, pos.z);
        (*unit_count_p)++;
    }

    if (*unit_count_p < 128) {
        ut_vec_p = &unit_vec[*unit_count_p];
        start = ut_vec_p->start;
        end = ut_vec_p->end;
        normal = ut_vec_p->normal;
        bounds = &ut_vec_p->wall_bounds;

        mCoBG_SetLinePos(start, -(size->left_size * rate), (size->down_size * rate) + tab_data.t0);
        mCoBG_SetLinePos(end, -(size->left_size * rate), -(size->up_size * rate) - tab_data.t0);
        mCoBG_SetBaseOffset(start, end, base_ofs);
        mCoBG_SetMoveBgHeightInf(bounds, &pos, height);
        mCoBG_GetNorm(normal, 1);
        ut_vec_p->wall_name = mCoBG_WALL_LEFT;
        ut_vec_p->normal_angle = -16384;
        mCoBG_MakeCommonData(ut_vec_p, regist);
        mCoBG_RotateMoveBgCollisionData(ut_vec_p, angleY_rad);
        ut_vec_p->normal_angle += angleY;
        mCoBG_PlusLinePos(start, pos.x, pos.z);
        mCoBG_PlusLinePos(end, pos.x, pos.z);
        (*unit_count_p)++;
    }

    if (*unit_count_p < 128) {
        ut_vec_p = &unit_vec[*unit_count_p];
        start = ut_vec_p->start;
        end = ut_vec_p->end;
        normal = ut_vec_p->normal;
        bounds = &ut_vec_p->wall_bounds;

        mCoBG_SetLinePos(start, (size->right_size * rate) + tab_data.t0, (size->down_size * rate));
        mCoBG_SetLinePos(end, -(size->left_size * rate) - tab_data.t0, (size->down_size * rate));
        mCoBG_SetBaseOffset(start, end, base_ofs);
        mCoBG_SetMoveBgHeightInf(bounds, &pos, height);
        mCoBG_GetNorm(normal, 2);
        ut_vec_p->wall_name = mCoBG_WALL_DOWN;
        ut_vec_p->normal_angle = 0;
        mCoBG_MakeCommonData(ut_vec_p, regist);
        mCoBG_RotateMoveBgCollisionData(ut_vec_p, angleY_rad);
        ut_vec_p->normal_angle += angleY;
        mCoBG_PlusLinePos(start, pos.x, pos.z);
        mCoBG_PlusLinePos(end, pos.x, pos.z);
        (*unit_count_p)++;
    }

    if (*unit_count_p < 128) {
        ut_vec_p = &unit_vec[*unit_count_p];
        start = ut_vec_p->start;
        end = ut_vec_p->end;
        normal = ut_vec_p->normal;
        bounds = &ut_vec_p->wall_bounds;

        mCoBG_SetLinePos(start, (size->right_size * rate), -(size->up_size * rate) - tab_data.t0);
        mCoBG_SetLinePos(end, (size->right_size * rate), (size->down_size * rate) + tab_data.t0);
        mCoBG_SetBaseOffset(start, end, base_ofs);
        mCoBG_SetMoveBgHeightInf(bounds, &pos, height);
        mCoBG_GetNorm(normal, 3);
        ut_vec_p->wall_name = mCoBG_WALL_RIGHT;
        ut_vec_p->normal_angle = 16384;
        mCoBG_MakeCommonData(ut_vec_p, regist);
        mCoBG_RotateMoveBgCollisionData(ut_vec_p, angleY_rad);
        ut_vec_p->normal_angle += angleY;
        mCoBG_PlusLinePos(start, pos.x, pos.z);
        mCoBG_PlusLinePos(end, pos.x, pos.z);
        (*unit_count_p)++;
    }
}

// Native N64 receives the actor, unlike the later GC position-pointer interface.
void mCoBG_MakeMoveBgVector(mCoBG_vec_info_c* vec_info, mCoBG_mBgMgr_c* mgr, Actor* actor, u8 check_type) {
    s32 bg_count = mgr->count;
    s32 i;
    s32 count = 0;
    mCoBG_bg_regist_c** slots = mgr->regist_p;

    if (bg_count != 0) {
        for (i = 0; i < 64; i++) {
            if (slots[i] != NULL) {
                xyz_t* pos = slots[i]->wpos;
                if (func_800DAE2C_jp(actor->world.pos.x, actor->world.pos.z, pos->x, pos->z) < slots[i]->active_dist) {
                    mCoBG_SizeData2CollisionData(slots[i], vec_info, check_type, i);
                    count++;
                    if (count >= bg_count) {
                        break;
                    }
                }
            }
        }
    }
}

f32 func_8006C5A8_jp(s16 now, s16 start, s16 end, f32 start_val, f32 end_val) {
    if (start == end) {
        return start_val;
    }
    if (now <= start) {
        return start_val;
    }
    if (now >= end) {
        return end_val;
    }
    return (f32)(now - start) * ((end_val - start_val) / (f32)(end - start)) + start_val;
}

void mCoBG_CalcTimerDecalCircleOne(mCoBG_regist_circle_info_c* regist, mCoBG_column_c* col_circle) {
    if (regist->in_use == TRUE) {
        if (regist->start_timer != -100) {
            regist->now_radius = func_8006C5A8_jp(regist->start_timer - regist->now_timer, 0, regist->start_timer, regist->start_radius, regist->end_radius);
            col_circle->pos = regist->pos;
            col_circle->height = regist->pos.y;
            col_circle->radius = regist->now_radius;
            col_circle->atr_wall = TRUE;
            col_circle->ux = (s32)(col_circle->pos.x / 40.0f);
            col_circle->uz = (s32)(col_circle->pos.z / 40.0f);
            regist->now_timer--;
            if (regist->now_timer < 0) {
                regist->in_use = FALSE;
                D_801041AC_jp--;
            }
        }
    }
}

void mCoBG_CalcTimerDecalCircle(void) {
    s32 i;
    mCoBG_regist_circle_info_c* regist = B_80123F80_jp;
    mCoBG_column_c* col_circle = B_80123FA0_jp;

    if (D_801041AC_jp > 0) {
        for (i = 0; i < 1; i++) {
            mCoBG_CalcTimerDecalCircleOne(regist, col_circle);
            regist++;
            col_circle++;
        }
    }
}

// Preserve the original one-slot allocation and unconditional -1 return.
s32 mCoBG_RegistDecalCircle(const xyz_t* pos, f32 start_radius, f32 end_radius, s16 timer) {
    s32 i;
    mCoBG_regist_circle_info_c* regist = B_80123F80_jp;
    mCoBG_column_c* col_circle = B_80123FA0_jp;

    if (D_801041AC_jp < 1) {
        for (i = 0; i < 1; i++) {
            if (regist->in_use == FALSE) {
                bzero(regist, sizeof(B_80123F80_jp));
                bzero(col_circle, sizeof(mCoBG_column_c));
                regist->in_use = TRUE;
                regist->pos = *pos;
                regist->start_radius = start_radius;
                regist->end_radius = end_radius;
                regist->now_radius = start_radius;
                regist->start_timer = timer;
                regist->now_timer = timer;
                mCoBG_CalcTimerDecalCircleOne(regist, col_circle);
                D_801041AC_jp++;
            }
            regist++;
            col_circle++;
        }
    }
    return -1;
}

void mCoBG_InitDecalCircle(void) {
    bzero(B_80123F80_jp, sizeof(B_80123F80_jp));
    bzero(B_80123FA0_jp, sizeof(B_80123FA0_jp));
    D_801041AC_jp = 0;
}

void mCoBG_CrossOffDecalCircle(s32 idx) {
    if (idx >= 0 && idx < 1) {
        bzero(&B_80123F80_jp[idx], sizeof(mCoBG_regist_circle_info_c));
        bzero(&B_80123FA0_jp[idx], sizeof(B_80123FA0_jp));
        D_801041AC_jp--;
    }
}

/* Native development-stage checks contain overlapping money-tree categories. */
#define COLUMN_FRUIT_STAGE(item, stage)              \
    ((item) == TREE_APPLE_##stage ||                 \
     (item) == TREE_ORANGE_##stage ||                \
     (item) == TREE_PEACH_##stage ||                 \
     (item) == TREE_PEAR_##stage ||                  \
     (item) == TREE_CHERRY_##stage)

#define COLUMN_MONEY_STAGE(item, stage)              \
    ((item) == TREE_1000BELLS_##stage ||             \
     (item) == TREE_10000BELLS_##stage ||            \
     (item) == TREE_30000BELLS_##stage)

#define COLUMN_TREE_STAGE(item, stage)               \
    ((item) == TREE_##stage ||                       \
     COLUMN_FRUIT_STAGE(item, stage) ||              \
     COLUMN_MONEY_STAGE(item, stage) ||              \
     COLUMN_MONEY_STAGE(item, stage) ||              \
     (item) == TREE_100BELLS_##stage)

#define COLUMN_FULL_TREE(item)                       \
    ((item) == TREE ||                               \
     COLUMN_FRUIT_STAGE(item, FRUIT) ||              \
     (item) == TREE_1000BELLS ||                     \
     (item) == TREE_10000BELLS ||                    \
     (item) == TREE_30000BELLS ||                    \
     (item) == TREE_100BELLS ||                      \
     COLUMN_FRUIT_STAGE(item, NOFRUIT_0) ||          \
     COLUMN_FRUIT_STAGE(item, NOFRUIT_1) ||          \
     COLUMN_FRUIT_STAGE(item, NOFRUIT_2) ||          \
     (item) == 0x005E ||                             \
     (item) == 0x005F ||                             \
     (item) == 0x0060 ||                             \
     (item) == 0x0061 ||                             \
     (item) == 0x0069)

#define COLUMN_HOLE(item)                            \
    (((item) >= 0x0011 && (item) <= 0x0029) ||       \
     (item) == 0x005D || (item) == 0x1F3D)

#define COLUMN_ROCK(item)                            \
    (((item) >= 0x0063 && (item) <= 0x0067) ||       \
     ((item) >= 0x006A && (item) <= 0x006E) ||       \
     (item) == 0x006F)

s32 mCoBG_MakeOneColumnCollisionData(
    mCoBG_column_c* col,
    mCoBG_UnitInfo_c* ut_info,
    s32 old_on_ground,
    u16 exclude_start,
    u16 exclude_end) {
    if (ut_info->item < exclude_start ||
        exclude_end < ut_info->item) {
        if (old_on_ground == TRUE && COLUMN_HOLE(ut_info->item)) {
            col->pos.x = 20.0f + 40.0f * ut_info->ut_x;
            col->pos.z = 20.0f + 40.0f * ut_info->ut_z;
            col->pos.y = 0.0f;
            col->ux = ut_info->ut_x;
            col->uz = ut_info->ut_z;
            col->pos.y =
                mCoBG_GetBgY_OnlyCenter_FromWpos2(col->pos, 0.0f);
            col->height = col->pos.y;
            col->radius = 19.0f;
            col->atr_wall = TRUE;
            return TRUE;
        }

        if (COLUMN_TREE_STAGE(ut_info->item, S0)) {
            col->pos.x = 20.0f + 40.0f * ut_info->ut_x;
            col->pos.z = 20.0f + 40.0f * ut_info->ut_z;
            col->pos.y = 0.0f;
            col->pos.y =
                mCoBG_GetBgY_OnlyCenter_FromWpos2(col->pos, 0.0f);
            col->height = col->pos.y + 30.0f;
            col->ux = ut_info->ut_x;
            col->uz = ut_info->ut_z;
            col->radius = 19.0f;
            col->atr_wall = FALSE;
            return TRUE;
        }

        if (COLUMN_TREE_STAGE(ut_info->item, S1)) {
            col->pos.x = 20.0f + 40.0f * ut_info->ut_x;
            col->pos.z = 20.0f + 40.0f * ut_info->ut_z;
            col->pos.y = 0.0f;
            col->pos.y =
                mCoBG_GetBgY_OnlyCenter_FromWpos2(col->pos, 0.0f);
            col->height = col->pos.y + 40.0f;
            col->ux = ut_info->ut_x;
            col->uz = ut_info->ut_z;
            col->radius = 19.0f;
            col->atr_wall = FALSE;
            return TRUE;
        }

        if (COLUMN_TREE_STAGE(ut_info->item, S2)) {
            col->pos.x = 20.0f + 40.0f * ut_info->ut_x;
            col->pos.z = 20.0f + 40.0f * ut_info->ut_z;
            col->pos.y = 0.0f;
            col->pos.y =
                mCoBG_GetBgY_OnlyCenter_FromWpos2(col->pos, 0.0f);
            col->height = col->pos.y + 60.0f;
            col->ux = ut_info->ut_x;
            col->uz = ut_info->ut_z;
            col->radius = 19.0f;
            col->atr_wall = FALSE;
            return TRUE;
        }

        if (COLUMN_FULL_TREE(ut_info->item) ||
            ut_info->item == 0x1F3E) {
            col->pos.x = 20.0f + 40.0f * ut_info->ut_x;
            col->pos.z = 20.0f + 40.0f * ut_info->ut_z;
            col->pos.y = 0.0f;
            col->pos.y =
                mCoBG_GetBgY_OnlyCenter_FromWpos2(col->pos, 0.0f);
            col->height = col->pos.y + 80.0f;
            col->ux = ut_info->ut_x;
            col->uz = ut_info->ut_z;
            col->radius = 19.0f;
            col->atr_wall = FALSE;
            return TRUE;
        }

        if (ut_info->item >= 1 && ut_info->item <= 4) {
            col->pos.x = 20.0f + 40.0f * ut_info->ut_x;
            col->pos.z = 20.0f + 40.0f * ut_info->ut_z;
            col->pos.y = 0.0f;
            col->pos.y =
                mCoBG_GetBgY_OnlyCenter_FromWpos2(col->pos, 0.0f);
            col->ux = ut_info->ut_x;
            col->uz = ut_info->ut_z;

            if (ut_info->item == 1) {
                col->radius = 10.0f;
                col->height = col->pos.y + 30.0f;
            } else {
                col->radius = 18.0f;
                col->height = col->pos.y + 30.0f;
            }

            col->atr_wall = FALSE;
            return TRUE;
        }

        if (COLUMN_ROCK(ut_info->item)) {
            col->pos.x = 20.0f + 40.0f * ut_info->ut_x;
            col->pos.z = 20.0f + 40.0f * ut_info->ut_z;
            col->pos.y =
                mCoBG_GetBgY_OnlyCenter_FromWpos2(col->pos, 0.0f);
            col->ux = ut_info->ut_x;
            col->uz = ut_info->ut_z;
            col->radius = 19.0f;
            col->height = col->pos.y + 31.5f;
            col->atr_wall = FALSE;
            return TRUE;
        }

        if (ut_info->item == 0xF001 ||
            ut_info->item == 0xF002 ||
            ut_info->item == 0xF003 ||
            ut_info->item == 0xF004) {
            col->pos.x = 20.0f + 40.0f * ut_info->ut_x;
            col->pos.z = 20.0f + 40.0f * ut_info->ut_z;
            col->pos.y =
                mCoBG_GetBgY_OnlyCenter_FromWpos2(col->pos, 0.0f);
            col->ux = ut_info->ut_x;
            col->uz = ut_info->ut_z;
            col->radius = 15.0f;
            col->height = col->pos.y + 50.0f;
            col->atr_wall = FALSE;
            return TRUE;
        }

        if (ut_info->item == 0xF0EE) {
            col->pos.x = 20.0f + 40.0f * ut_info->ut_x;
            col->pos.z = 20.0f + 40.0f * ut_info->ut_z;
            col->pos.y =
                mCoBG_GetBgY_OnlyCenter_FromWpos2(col->pos, 0.0f);
            col->radius = 19.0f;
            col->height = col->pos.y + 45.0f;
            col->ux = ut_info->ut_x;
            col->uz = ut_info->ut_z;
            col->atr_wall = FALSE;
            return TRUE;
        }

        if (ut_info->item == 0xF100) {
            col->pos.x = 20.0f + 40.0f * ut_info->ut_x;
            col->pos.z = 20.0f + 40.0f * ut_info->ut_z;
            col->pos.y =
                mCoBG_GetBgY_OnlyCenter_FromWpos2(col->pos, 0.0f);
            col->radius = 19.0f;
            col->height = col->pos.y + 160.0f;
            col->ux = ut_info->ut_x;
            col->uz = ut_info->ut_z;
            col->atr_wall = FALSE;
            return TRUE;
        }
    }

    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006D3B0_jp.s")

void mCoBG_ColumnCheck_NormalWall(xyz_t* rev, mCoBG_ActorInf_c* actor_info, const xyz_t* pos, const xyz_t* old_pos, mCoBG_column_c* col, s16 attr_wall) {
    f32 ground_dist = actor_info->ground_dist;
    f32 now_y = ground_dist + pos->y;

    if (mCoBG_JudgePointInCircle_Xyz(old_pos, &col->pos, col->radius) == FALSE && (col->height >= (now_y + 3.0f))) {
        f32 dx = pos->x - col->pos.x;
        f32 dz = pos->z - col->pos.z;
        f32 dist = sqrtf(SQ(dx) + SQ(dz));
        f32 check_dist = actor_info->range + col->radius;

        if (dist < check_dist) {
            xyz_t rev_vec;
            f32 rev_dist = check_dist - dist;
            xyz_t rev_unit_vec;
            mCoBG_WallHeight_c height;
            s16 angle = atans_table(dz, dx);
            f32 div;

            rev_vec.x = pos->x - col->pos.x;
            rev_vec.y = 0.0f;
            rev_vec.z = pos->z - col->pos.z;

            if ((fabsf(dist) < 0.008f)) {
                div = 1.0f;
            } else {
                div = 1.0f / dist;
            }

            rev_unit_vec.x = rev_vec.x * div;
            rev_unit_vec.y = 0.0f;
            rev_unit_vec.z = rev_vec.z * div;

            rev->x = rev_unit_vec.x * rev_dist;
            rev->y = rev_unit_vec.y * rev_dist;
            rev->z = rev_unit_vec.z * rev_dist;
            height.top = col->height;
            height.bot = col->pos.y;
            mCoBG_RegistCollisionWallInfo(actor_info, actor_info->wall_info, &height, angle, FALSE);
        } else {
            f32 diff = dist - check_dist;

            if (diff > 0.0f && diff < 2.7f) {
                mCoBG_WallHeight_c height;
                s16 angle = atans_table(dz, dx);

                height.top = col->height;
                height.bot = col->pos.y;
                mCoBG_RegistCollisionWallInfo(actor_info, actor_info->wall_info, &height, angle, FALSE);
            }
        }
    }
}

void mCoBG_ColumnCheckOldOnGround_AttrWall(xyz_t* rev, mCoBG_ActorInf_c* actor_info, const xyz_t* pos, const xyz_t* old_pos, mCoBG_column_c* col) {
    if (mCoBG_JudgePointInCircle_Xyz(old_pos, &col->pos, col->radius) == FALSE) {
        f32 dx = pos->x - col->pos.x;
        f32 dz = pos->z - col->pos.z;
        f32 dist = sqrtf(SQ(dx) + SQ(dz));
        f32 check_dist = actor_info->range + col->radius;

        if (dist < check_dist) {
            xyz_t rev_vec;
            f32 rev_dist = check_dist - dist;
            xyz_t rev_unit_vec;
            s16 angle = atans_table(dz, dx);
            f32 div;

            rev_vec.x = pos->x - col->pos.x;
            rev_vec.y = 0.0f;
            rev_vec.z = pos->z - col->pos.z;

            if ((fabsf(dist) < 0.008f)) {
                div = 1.0f;
            } else {
                div = 1.0f / dist;
            }

            rev_unit_vec.x = rev_vec.x * div;
            rev_unit_vec.y = 0.0f;
            rev_unit_vec.z = rev_vec.z * div;

            rev->x = rev_unit_vec.x * rev_dist;
            rev->y = rev_unit_vec.y * rev_dist;
            rev->z = rev_unit_vec.z * rev_dist;
            mCoBG_RegistCollisionWallInfo(actor_info, actor_info->wall_info, NULL, angle, TRUE);
        } else {
            f32 diff = dist - check_dist;

            if (diff > 0.0f && diff < 2.7f) {
                s16 angle = atans_table(dz, dx);

                mCoBG_RegistCollisionWallInfo(actor_info, actor_info->wall_info, NULL, angle, TRUE);
            }
        }
    }
}

void mCoBG_ColumnCheckNotOldOnGround_AttrWall(xyz_t* rev UNUSED, mCoBG_ActorInf_c* actor_info UNUSED, const xyz_t* pos UNUSED, const xyz_t* old_pos UNUSED, mCoBG_column_c* col UNUSED) {
    // No attribute-column correction for actors that were not on the ground.
}

void mCoBG_ColumnCheck_AttrWall(xyz_t* rev, mCoBG_ActorInf_c* actor_info, const xyz_t* pos, const xyz_t* old_pos, mCoBG_column_c* col, s16 attr_wall) {
    if (attr_wall != FALSE) {

        (*D_801041B0_jp[actor_info->old_on_ground])(rev, actor_info, pos, old_pos, col);
    }
}

void mCoBG_ColumnWallCheck(xyz_t* rev, mCoBG_ActorInf_c* actor_info, const xyz_t* pos, mCoBG_column_c* col, s32 col_count, s16 attr_wall) {

    *rev = D_801041CC_jp;
    if (col_count != 0) {
        s32 i;

        for (i = 0; i < col_count; i++) {
            xyz_t reverse = D_801041B8_jp;
            xyz_t tmp_pos;

            tmp_pos.x = pos->x + rev->x;
            tmp_pos.y = pos->y + rev->y;
            tmp_pos.z = pos->z + rev->z;
            (*D_801041C4_jp[col->atr_wall])(&reverse, actor_info, &tmp_pos, &actor_info->old_center_pos, col, attr_wall);
            rev->x += reverse.x;
            rev->z += reverse.z;
            rev->y = 0.0f;

            col++;
        }
    }
}

f32 mCoBG_GetBGHeight_Column(const xyz_t* pos, mCoBG_UnitInfo_c* ut_info) {
    mCoBG_column_c col;

    if (mCoBG_MakeOneColumnCollisionData(&col, ut_info, FALSE, 0, 0) && mCoBG_JudgePointInCircle_Xyz(pos, &col.pos, col.radius)) {
        return col.height;
    }

    return 0.0f;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006DA1C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006DE00_jp.s")

s32 mCoBG_JudgeWallFromVector(f32* speed, f32* normal) {
    f32 y = mCoBG_Get2VectorAngleF(speed, normal, mCoBG_UNIT_DEGREE);

    if (ABS(y) > 89.5f) {
        return TRUE;
    }

    return FALSE;
}

s32 mCoBG_RoughCheckWallHeight(f32 bot_y, mCoBG_WallBounds_c* bounds) {
    f32 y = bot_y + 3.0f;

    if (y <= bounds->start_top || y <= bounds->end_top) {
        return TRUE;
    }

    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006DFE4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006E0AC_jp.s")

s32 mCoBG_SearchWallFront(f32* point, mCoBG_unit_vec_info_c* unit_vec) {
    return mCoBG_GetPointInfoFrontLine(unit_vec->start, point, unit_vec->normal);
}

s32 mCoBG_Check45Angle(s16 angle0, s16 angle1) {
    if (ABS(angle1 - angle0) <= (u16)8192 || ABS(angle1 - angle0) >= (u16)(57343)) {
        return TRUE;
    }

    return FALSE;
}

void mCoBG_RegistWallCount(mCoBG_CheckResult* col_res, mCoBG_WallInfo* info, s16 angle) {
    s32 i;
    u32 count;

    count = 0;
    for (i = 0; i < 2; i++) {
        if (info[i].angleY != 0xB6) {
            count++;
        }
    }

    col_res->unk3 = count;
    if (count == 2) {
        f32 r0 = ((f32)info[0].angleY * 0.0000958738f);
        f32 x0 = sinf_table(r0);
        f32 z0 = cosf_table(r0);
        f32 r1 = ((f32)info[1].angleY * 0.0000958738f);
        f32 x1 = sinf_table(r1);
        f32 z1 = cosf_table(r1);
        s16 avg_angle = atans_table((z0 + z1) * 0.5f, (x0 + x1) * 0.5f);

        if (mCoBG_Check45Angle((32768-1) + avg_angle, angle)) {
            col_res->unk11 = TRUE;
        }
    }
}

void mCoBG_MakeHitWallFalg(mCoBG_CheckResult* col_res, mCoBG_WallInfo* wall_info) {
    s32 i;

    for (i = 0; i < 2; i++) {
        switch (wall_info[i].type) {
            case 0:
                col_res->hitWall |= mCoBG_HIT_WALL;
                break;
            case 1:
                col_res->unk1 |= mCoBG_HIT_WALL;
                break;
        }
    }
}

void mCoBG_SearchColOwnPart(s16 actor_angleY, s16 wall_angleY, mCoBG_Check* check_p, s16 wall_type) {
    if (mCoBG_Check45Angle((wall_angleY + 32768-1), actor_angleY)) {
        if (wall_type == 0) {
            check_p->colResult.hitWall |= mCoBG_HIT_WALL_FRONT;
            check_p->unk2C = wall_angleY;
            check_p->colResult.unk11 = TRUE;
        } else {
            check_p->colResult.unk1 |= mCoBG_HIT_WALL_FRONT;
            check_p->unk2C = wall_angleY;
            check_p->colResult.unk11 = TRUE;
        }
    } else if (mCoBG_Check45Angle((wall_angleY + -16384), actor_angleY)) {
        if (wall_type == 0) {
            check_p->colResult.hitWall |= mCoBG_HIT_WALL_RIGHT;
        } else {
            check_p->colResult.unk1 |= mCoBG_HIT_WALL_RIGHT;
        }
    } else if (mCoBG_Check45Angle((wall_angleY + 16384), actor_angleY)) {
        if (wall_type == 0) {
            check_p->colResult.hitWall |= mCoBG_HIT_WALL_LEFT;
        } else {
            check_p->colResult.unk1 |= mCoBG_HIT_WALL_LEFT;
        }
    } else if (mCoBG_Check45Angle(wall_angleY, actor_angleY)) {
        if (wall_type == 0) {
            check_p->colResult.hitWall |= mCoBG_HIT_WALL_BACK;
        } else {
            check_p->colResult.unk1 |= mCoBG_HIT_WALL_BACK;
        }
    }
}

void mCoBG_MakePartDirectHitWallFlag(Actor* actorx) {
    mCoBG_Check* check_p = &actorx->colCheck;
    s32 count = check_p->colResult.unk3;
    s16 wall_angleY;
    s16 wall_type;
    s16 actor_angleY = actorx->shape.rot.y;
    s32 i;

    if (check_p->colResult.hitWall != 0 || check_p->colResult.unk1 != 0) {
        for (i = 0; i < count; i++) {
            wall_angleY = check_p->wallInfo[i].angleY;
            wall_type = check_p->wallInfo[i].type;
            mCoBG_SearchColOwnPart(actor_angleY, wall_angleY, check_p, wall_type);
        }
    }

    if (count == 2) {
        u16 dangle = check_p->wallInfo[0].angleY - check_p->wallInfo[1].angleY;

        if (dangle > (32768-3) && dangle < (32768+3)) {
            check_p->colResult.unk9 = TRUE;
        }

        if (check_p->wallInfo[0].type == 0 && check_p->wallInfo[1].type == 0 && dangle < 12288) {
            check_p->colResult.unk9 = TRUE;
        }
    }
}

s16 mCoBG_GetWallKind(mCoBG_unit_vec_info_c* unit_vec) {
    if (unit_vec->regist_p != NULL) {
        return mCoBG_WALL_KIND_MOVE;
    }

    if (unit_vec->atr_wall) {
        return mCoBG_WALL_KIND_ATTRIBUTE;
    }

    return mCoBG_WALL_KIND_NORMAL;
}

void mCoBG_Cross2Reverse_NormalWall(f32* reverse, mCoBG_unit_vec_info_c* unit_vec, f32* actor_start, f32* actor_end, mCoBG_ActorInf_c* actor_inf, Actor* actorx) {

    if (mCoBG_RoughCheckWallHeight((actor_inf->old_ground_y + actor_inf->ground_y) * 0.5f, &unit_vec->wall_bounds)) {
        mCoBG_WallHeight_c height;

        if (func_8006E0AC_jp(&height, (actor_inf->old_ground_y + actor_inf->ground_y) * 0.5f, unit_vec, actor_start)) {
            if (mCoBG_GetCrossJudge_2Vector(actor_start, actor_end, unit_vec->start, unit_vec->end)) {
                f32 dist;
                f32 rev_dist;

                mCoBG_GetDistPointAndLine2D_Norm(&dist, unit_vec->start, unit_vec->end, unit_vec->normal, actor_end);
                rev_dist = actor_inf->range + dist + 0.00001f;

                reverse[0] = unit_vec->normal[0] * rev_dist;
                reverse[1] = unit_vec->normal[1] * rev_dist;
                mCoBG_RegistCollisionWallInfo(actor_inf, actor_inf->wall_info, &height, unit_vec->normal_angle, unit_vec->atr_wall);
                if (unit_vec->regist_p != NULL) {
                    mCoBG_SetMoveBgContactSide(unit_vec->regist_p, actorx, unit_vec->normal_angle);
                }
            }
        }
    }
}

void mCoBG_Cross2Reverse_AttributeWall(f32* reverse, mCoBG_unit_vec_info_c* unit_vec, f32* actor_start, f32* actor_end, mCoBG_ActorInf_c* actor_inf, Actor* actorx) {
    if (mCoBG_GetCrossJudge_2Vector(actor_start, actor_end, unit_vec->start, unit_vec->end)) {
        f32 cross[2];

        mCoBG_GetCross2Line(cross, actor_start, actor_end, unit_vec->start, unit_vec->end);
        reverse[0] = cross[0] - actor_end[0];
        reverse[1] = cross[1] - actor_end[1];
        mCoBG_RegistCollisionWallInfo(actor_inf, actor_inf->wall_info, NULL, unit_vec->normal_angle, unit_vec->atr_wall);
    }
}

void mCoBG_Cross2Reverse(f32* reverse, mCoBG_unit_vec_info_c* unit_vec, s32 unit, f32* actor_start, f32* actor_end, mCoBG_ActorInf_c* actor_info, Actor* actorx) {
    f32 speed[2];

    speed[0] = actor_end[0] - actor_start[0];
    speed[1] = actor_end[1] - actor_start[1];

    if (mCoBG_GetPointInfoFrontLine(unit_vec->start, actor_start, unit_vec->normal) && mCoBG_JudgeWallFromVector(speed, unit_vec->normal)) {

        s16 kind = mCoBG_GetWallKind(unit_vec);

        (*D_801041E4_jp[kind])(reverse, unit_vec, actor_start, actor_end, actor_info, actorx);
    }
}

s32 mCoBG_Distance2Reverse_NormalWall(f32* reverse, mCoBG_unit_vec_info_c* unit_vec, f32* actor_start, f32* actor_end, mCoBG_ActorInf_c* actor_info, Actor* actorx) {
    f32 dist;

    if (mCoBG_GetDistPointAndLine2D_Norm(&dist, unit_vec->start, unit_vec->end, unit_vec->normal, actor_end)) {
        mCoBG_WallHeight_c height;

        if (dist < actor_info->range) {

            if (mCoBG_RoughCheckWallHeight((actor_info->old_ground_y + actor_info->ground_y) * 0.5f, &unit_vec->wall_bounds) && func_8006E0AC_jp(&height, (actor_info->old_ground_y + actor_info->ground_y) * 0.5f, unit_vec, actor_end)) {
                f32 rev_dist = (actor_info->range - dist) + 0.00001f;

                reverse[0] = unit_vec->normal[0] * rev_dist;
                reverse[1] = unit_vec->normal[1] * rev_dist;
                mCoBG_RegistCollisionWallInfo(actor_info, actor_info->wall_info, &height, unit_vec->normal_angle, unit_vec->atr_wall);

                if (unit_vec->regist_p != NULL) {
                    mCoBG_SetMoveBgContactSide(unit_vec->regist_p, actorx, unit_vec->normal_angle);
                }

                return TRUE;
            }
        } else if (ABS(dist - actor_info->range) < 2.7f && mCoBG_RoughCheckWallHeight((actor_info->old_ground_y + actor_info->ground_y) * 0.5f, &unit_vec->wall_bounds) && func_8006E0AC_jp(&height, (actor_info->old_ground_y + actor_info->ground_y) * 0.5f, unit_vec, actor_end)) {
            mCoBG_RegistCollisionWallInfo(actor_info, actor_info->wall_info, &height, unit_vec->normal_angle, unit_vec->atr_wall);

            if (unit_vec->regist_p != NULL) {
                mCoBG_SetMoveBgContactSide(unit_vec->regist_p, actorx, unit_vec->normal_angle);
            }

            return TRUE;
        }
    }

    return FALSE;
}

void mCoBG_GetSpecialDistanceReverse(f32* reverse, f32* actor_end, mCoBG_unit_vec_info_c* unit_vec, f32* cross0, f32* cross1, f32* edge) {
    if (!mCoBG_GetPointInfoFrontLine(unit_vec->start, cross0, unit_vec->normal)) {
        reverse[0] = edge[0] - cross0[0];
        reverse[1] = edge[1] - cross0[1];
    } else if (!mCoBG_GetPointInfoFrontLine(unit_vec->start, cross1, unit_vec->normal)) {
        reverse[0] = edge[0] - cross1[0];
        reverse[1] = edge[1] - cross1[1];
    }
}

s32 mCoBG_CheckDistSPCheck(mCoBG_unit_vec_info_c* unit_vec, f32* point) {
    s32 count = B_801250E0_jp.unit_count;
    mCoBG_unit_vec_info_c* cur_unit_vec_p = B_801250E0_jp.unit;
    f32* start;
    f32* end;
    s32 i;

    for (i = 0; i < count; i++) {
        if (cur_unit_vec_p != unit_vec) {
            start = cur_unit_vec_p->start;
            end = cur_unit_vec_p->end;

            if ((ABS(start[0] - point[0]) < 0.1f && ABS(start[1] - point[1]) < 0.1f) ||
                (ABS(end[0] - point[0]) < 0.1f && ABS(end[1] - point[1]) < 0.1f)) {
                if ((u16)(unit_vec->normal_angle - cur_unit_vec_p->normal_angle) < (16384-0x100)) {
                    return FALSE;
                }
            }
        }

        cur_unit_vec_p++;
    }

    return TRUE;
}

s32 mCoBG_Distance2Reverse_NormalWall_Special(f32* reverse, mCoBG_unit_vec_info_c* unit_vec, f32* actor_start, f32* actor_end, mCoBG_ActorInf_c* actor_info, Actor* actorx) {
    if (mCoBG_GetPointInfoFrontLine(unit_vec->start, actor_end, unit_vec->normal) && mCoBG_GetPointInfoFrontLine(unit_vec->start, actor_start, unit_vec->normal)) {
        f32 dist;

        mCoBG_GetDistPointAndLine2D_Norm(&dist, unit_vec->start, unit_vec->end, unit_vec->normal, actor_end);
        if (dist < actor_info->range) {
            f32 cross0[2];
            f32 cross1[2];

            if (mCoBG_JudgePointInCircle(unit_vec->start, actor_end, actor_info->range)) {
                if (!mCoBG_CheckDistSPCheck(unit_vec, actor_end)) {
                    return FALSE;
                }

                if (func_8006818C_jp(cross0, cross1, unit_vec->start, unit_vec->normal, actor_end, actor_info->range)) {
                    mCoBG_WallHeight_c height;

                    height.top = unit_vec->wall_bounds.start_top;
                    height.bot = unit_vec->wall_bounds.start_btm;
                    if (((actor_info->old_ground_y + actor_info->ground_y) * 0.5f) + 3.0f <= height.top) {
                        mCoBG_GetSpecialDistanceReverse(reverse, actor_end, unit_vec, cross0, cross1, unit_vec->start);
                        mCoBG_RegistCollisionWallInfo(actor_info, actor_info->wall_info, &height, unit_vec->normal_angle, unit_vec->atr_wall);
                        if (unit_vec->regist_p != NULL) {
                            mCoBG_SetMoveBgContactSide(unit_vec->regist_p, actorx, unit_vec->normal_angle);
                        }

                        return TRUE;
                    }
                }
            } else if (mCoBG_JudgePointInCircle(unit_vec->end, actor_end, actor_info->range)) {
                if (!mCoBG_CheckDistSPCheck(unit_vec, actor_end)) {
                    return FALSE;
                }

                if (func_8006818C_jp(cross0, cross1, unit_vec->end, unit_vec->normal, actor_end, actor_info->range)) {
                    mCoBG_WallHeight_c height;

                    height.top = unit_vec->wall_bounds.end_top;
                    height.bot = unit_vec->wall_bounds.end_btm;
                    if (((actor_info->old_ground_y + actor_info->ground_y) * 0.5f) + 3.0f <= height.top) {
                        mCoBG_GetSpecialDistanceReverse(reverse, actor_end, unit_vec, cross0, cross1, unit_vec->end);
                        mCoBG_RegistCollisionWallInfo(actor_info, actor_info->wall_info, &height, unit_vec->normal_angle, unit_vec->atr_wall);
                        if (unit_vec->regist_p != NULL) {
                            mCoBG_SetMoveBgContactSide(unit_vec->regist_p, actorx, unit_vec->normal_angle);
                        }

                        return TRUE;
                    }
                }
            }
        }
    }

    return FALSE;
}

s32 mCoBG_Distance2Reverse_AttributeWall(f32* reverse, mCoBG_unit_vec_info_c* unit_vec, f32* actor_start, f32* actor_end, mCoBG_ActorInf_c* actor_info, Actor* actorx) {
    f32 dist;

    if (mCoBG_GetDistPointAndLine2D_Norm(&dist, unit_vec->start, unit_vec->end, unit_vec->normal, actor_end)) {
        if (dist < actor_info->range) {
            f32 rev_dist = (actor_info->range - dist) + 0.00001f;

            reverse[0] = unit_vec->normal[0] * rev_dist;
            reverse[1] = unit_vec->normal[1] * rev_dist;
            mCoBG_RegistCollisionWallInfo(actor_info, actor_info->wall_info, NULL, unit_vec->normal_angle, unit_vec->atr_wall);
            return TRUE;
        } else if (ABS(dist - actor_info->range) < 2.7f) {
            mCoBG_RegistCollisionWallInfo(actor_info, actor_info->wall_info, NULL, unit_vec->normal_angle, unit_vec->atr_wall);
            return TRUE;
        }
    }

    return FALSE;
}

s32 mCoBG_Distance2Reverse_AttributeWall_Special(f32* reverse, mCoBG_unit_vec_info_c* unit_vec, f32* actor_start, f32* actor_end, mCoBG_ActorInf_c* actor_info, Actor* actorx) {
    if (mCoBG_GetPointInfoFrontLine(unit_vec->start, actor_end, unit_vec->normal) && mCoBG_GetPointInfoFrontLine(unit_vec->start, actor_start, unit_vec->normal)) {
        f32 dist;

        mCoBG_GetDistPointAndLine2D_Norm(&dist, unit_vec->start, unit_vec->end, unit_vec->normal, actor_end);
        if (dist < actor_info->range) {
            f32 cross0[2];
            f32 cross1[2];

            if (mCoBG_JudgePointInCircle(unit_vec->start, actor_end, actor_info->range)) {
                if (!mCoBG_CheckDistSPCheck(unit_vec, actor_end)) {
                    return FALSE;
                }

                if (func_8006818C_jp(cross0, cross1, unit_vec->start, unit_vec->normal, actor_end, actor_info->range)) {
                    mCoBG_GetSpecialDistanceReverse(reverse, actor_end, unit_vec, cross0, cross1, unit_vec->start);
                    mCoBG_RegistCollisionWallInfo(actor_info, actor_info->wall_info, NULL, unit_vec->normal_angle, unit_vec->atr_wall);
                    return TRUE;
                }
            } else if (mCoBG_JudgePointInCircle(unit_vec->end, actor_end, actor_info->range)) {
                if (!mCoBG_CheckDistSPCheck(unit_vec, actor_end)) {
                    return FALSE;
                }

                if (func_8006818C_jp(cross0, cross1, unit_vec->end, unit_vec->normal, actor_end, actor_info->range)) {
                    mCoBG_GetSpecialDistanceReverse(reverse, actor_end, unit_vec, cross0, cross1, unit_vec->end);
                    mCoBG_RegistCollisionWallInfo(actor_info, actor_info->wall_info, NULL, unit_vec->normal_angle, unit_vec->atr_wall);
                    return TRUE;
                }
            }
        }
    }

    return FALSE;
}

void mCoBG_Distance2Reverse(f32* reverse, mCoBG_unit_vec_info_c* unit_vec, s32 unit, f32* actor_start, f32* actor_end, mCoBG_ActorInf_c* actor_info, Actor* actorx) {

    s16 kind;

    if (mCoBG_GetPointInfoFrontLine(unit_vec->start, actor_start, unit_vec->normal)) {
        switch (actor_info->check_type) {
            case 0:
                if (mCoBG_RangeCheckLinePoint(unit_vec->start, unit_vec->end, actor_start)) {
                    kind = mCoBG_GetWallKind(unit_vec);
                    (*D_801041F0_jp[kind])(reverse, unit_vec, actor_start, actor_end, actor_info, actorx);
                }
                break;
            default:
                kind = mCoBG_GetWallKind(unit_vec);
                (*D_801041FC_jp[kind])(reverse, unit_vec, actor_start, actor_end, actor_info, actorx);
                break;
        }
    }
}

void mCoBG_MergeSortFloat(f32* data, s32 first, s32 last) {
    if (first < last) {
        s32 middle = (first + last) >> 1;
        s32 pre_count = 0;
        s32 bk_count = 0;
        s32 set = first;
        s32 pre;
        s32 bk;

        mCoBG_MergeSortFloat(data, first, middle);
        mCoBG_MergeSortFloat(data, middle + 1, last);

        // load in the obttom half of the data
        for (pre = first; pre <= middle; pre++) {
            B_FLT_80124170_jp[pre_count++] = data[pre];
        }

        // load in the top half of the data
        for (bk = middle + 1; bk <= last; bk++) {
            B_FLT_80124278_jp[bk_count++] = data[bk];
        }

        // compare each item that was pre sorted
        pre = 0;
        bk = 0;
        while (pre < pre_count && bk < bk_count) {
            if (B_FLT_80124170_jp[pre] <= B_FLT_80124278_jp[bk]) {
                data[set++] = B_FLT_80124170_jp[pre++];
            } else {
                data[set++] = B_FLT_80124278_jp[bk++];
            }
        }

        while (pre < pre_count) {
            data[set++] = B_FLT_80124170_jp[pre++];
        }

        while (bk < bk_count) {
            data[set++] = B_FLT_80124278_jp[bk++];
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006F928_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_8006FE98_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80070290_jp.s")

f32 mCoBG_GetAreaYSlatingUnit(mCoBG_UnitInfo_c* unit_info, s16 type, s16 area) {
    switch (type) {
        case mCoBG_WALL_SLATE_UP:
            switch (area) {
                case mCoBG_AREA_S:
                case mCoBG_AREA_E:
                    return unit_info->collision->data.bot_right * 10.0f;
                case mCoBG_AREA_N:
                case mCoBG_AREA_W:
                    return unit_info->collision->data.top_left * 10.0f;
                default:
                    break;
            }
        // fallthrough
        case mCoBG_WALL_SLATE_DOWN:
            switch (area) {
                case mCoBG_AREA_N:
                case mCoBG_AREA_E:
                    return unit_info->collision->data.top_right * 10.0f;
                case mCoBG_AREA_W:
                case mCoBG_AREA_S:
                    return unit_info->collision->data.bot_left * 10.0f;
                default:
                    break;
            }
            break;
    }

    return 0.0f;
}

void mCoBG_GetCurrentCenterPosition(xyz_t* pos, Actor* actor) {
    *pos = actor->world.pos;
}

void mCoBG_GetOldCenterPosition(xyz_t* pos, Actor* actor) {
    *pos = actor->prevPos;
}

f32 func_8007075C_jp(s_xyz* angle, mCoBG_UnitInfo_c* unit_info) {
    xyz_t normal;
    s16 area;
    f32 ground_y;

    if (unit_info->collision->data.center != unit_info->collision->data.top_left ||
        unit_info->collision->data.center != unit_info->collision->data.bot_left ||
        unit_info->collision->data.center != unit_info->collision->data.bot_right ||
        unit_info->collision->data.center != unit_info->collision->data.top_right) {
        mCoBG_GetUnitArea(unit_info, &area);
        mCoBG_GetNormTriangle(&normal, angle, unit_info->collision, area);
        return func_800694DC_jp(&normal, unit_info) + func_8008907C_jp(unit_info->ut_x, unit_info->ut_z);
    } else {
        ground_y = func_8008907C_jp(unit_info->ut_x, unit_info->ut_z) + unit_info->collision->data.center * 10.0f;
        if (angle != NULL) {
            angle->x = 0;
            angle->y = 0;
            angle->z = 0;
        }
    }
    return ground_y;
}

f32 mCoBG_GetBGHeight_Normal_SlateGround(s_xyz* angle, mCoBG_UnitInfo_c* unit_info) {
    s16 area;
    f32 ground_normal_y;

    if (unit_info->collision->data.top_left != unit_info->collision->data.bot_right) {
        mCoBG_GetUnitArea(unit_info, &area);
        ground_normal_y = mCoBG_GetAreaYSlatingUnit(unit_info, mCoBG_WALL_SLATE_UP, area) + func_8008907C_jp(unit_info->ut_x, unit_info->ut_z);
    } else {
        mCoBG_GetUnitArea(unit_info, &area);
        ground_normal_y = mCoBG_GetAreaYSlatingUnit(unit_info, mCoBG_WALL_SLATE_DOWN, area) + func_8008907C_jp(unit_info->ut_x, unit_info->ut_z);
    }

    if (angle != NULL) {
        angle->x = 0;
        angle->y = 0;
        angle->z = 0;
    }

    return ground_normal_y;
}

f32 mCoBG_GetBGHeight_Normal(s_xyz* angle, mCoBG_UnitInfo_c* unit_info) {
    return (*D_80104220_jp[unit_info->collision->data.slate_flag & 1])(angle, unit_info);
}

void mCoBG_MakeJumpFlag_NotOldOnGround(mCoBG_CheckResult* result UNUSED, mCoBG_ActorInf_c* actor_info UNUSED, xyz_t* rev UNUSED, f32 ground_normal_y UNUSED) {
    // No jump flag is generated if the actor was not on the ground.
}

void mCoBG_MakeJumpFlag_OldOnGround(mCoBG_CheckResult* result, mCoBG_ActorInf_c* actor_info, xyz_t* rev, f32 ground_normal_y) {
    if (actor_info->ground_y + rev->y > (ground_normal_y + 0.01f)) {
        result->unk4 = TRUE;
    }
}

void mCoBG_MakeJumpFlag(mCoBG_CheckResult* result, mCoBG_ActorInf_c* actor_info, xyz_t* rev, f32 ground_normal_y) {

    (*D_80104228_jp[actor_info->old_on_ground & 1])(result, actor_info, rev, ground_normal_y);
}

s32 mCoBG_Pos2UnitPos(xyz_t* unit_pos, const xyz_t* pos) {
    xyz_t center_pos = RO_80116464_jp;

    *unit_pos = RO_80116464_jp;
    if (mFI_Wpos2UtCenterWpos(&center_pos, *pos)) {
        unit_pos->x = pos->x - center_pos.x;
        unit_pos->z = pos->z - center_pos.z;
        return TRUE;
    }

    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80070AE4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80070C68_jp.s")

u32 mCoBG_Wpos2Attribute(xyz_t pos, s8* cant_dig) {
    mCoBG_UnitInfo_c unit_info;
    u32 attr;
    s16 area;

    pos.y = 0.0f;
    mCoBG_Wpos2UnitInfo(&unit_info, pos);
    attr = unit_info.collision->data.unitAttribute;

    if (cant_dig != NULL) {
        *cant_dig = FALSE;
    }

    if (attr == mCoBG_ATTRIBUTE_HOLE) {
        return mCoBG_ATTRIBUTE_GRASS2;
    }

    if (attr == mCoBG_ATTRIBUTE_63) {
        mCoBG_GetUnitArea(&unit_info, &area);
        return mCoBG_SearchAttribute(pos, area, cant_dig);
    }

    if (attr >= mCoBG_ATTRIBUTE_SHALLOW0_NW && attr <= mCoBG_ATTRIBUTE_SHALLOW0_NE) {
        xyz_t unit_pos;

        if (mCoBG_Pos2UnitPos(&unit_pos, &pos)) {
            return func_80070C68_jp(attr, &unit_pos);
        }

        return mCoBG_ATTRIBUTE_SAND;
    }

    if (attr >= mCoBG_ATTRIBUTE_BRIDGE_NW && attr <= mCoBG_ATTRIBUTE_62) {
        if (cant_dig != NULL) {
            *cant_dig = TRUE;
        }

        if (attr >= mCoBG_ATTRIBUTE_BANK_N && attr <= mCoBG_ATTRIBUTE_62) {
            return mCoBG_ATTRIBUTE_GRASS2;
        }

        if (attr >= mCoBG_ATTRIBUTE_BRIDGE_NW && attr <= mCoBG_ATTRIBUTE_BRIDGE_C) {
            s32 idx;
            mCoBG_GetUnitArea(&unit_info, &area);
            idx = attr - mCoBG_ATTRIBUTE_BRIDGE_NW;
            return D_80104290_jp.bridge_water[idx][area];
        }

        if (attr >= mCoBG_ATTRIBUTE_BRIDGE_N && attr <= mCoBG_ATTRIBUTE_BRIDGE_S) {
            return mCoBG_ATTRIBUTE_STONE;
        }

        if (attr >= mCoBG_ATTRIBUTE_SHALLOW1_S && attr <= mCoBG_ATTRIBUTE_SHALLOW1_NE) {
            xyz_t unit_pos;

            if (mCoBG_Pos2UnitPos(&unit_pos, &pos)) {
                return func_80070C68_jp(attr, &unit_pos);
            }

            return mCoBG_ATTRIBUTE_SAND;
        }

        if (attr >= mCoBG_ATTRIBUTE_BANK_SE && attr <= mCoBG_ATTRIBUTE_BANK_SW) {
            s32 idx;
            mCoBG_GetUnitArea(&unit_info, &area);
            idx = attr - mCoBG_ATTRIBUTE_BANK_SE;
            return D_80104290_jp.bank_water[idx][area];
        }
    }

    return attr;
}

u32 mCoBG_SearchWaterAttributeFrom4Area(xyz_t pos) {
    mCoBG_UnitInfo_c unit_info;
    u32 attr;

    mCoBG_Wpos2UnitInfo(&unit_info, pos);
    attr = unit_info.collision->data.unitAttribute;
    return D_801042D0_jp[attr];
}

f32 mCoBG_GetBGHeight_NormalColumn(mCoBG_UnitInfo_c* unit_info, s_xyz* ground_angle, const xyz_t* pos) {
    s_xyz normal_ground_angle;
    f32 normal_ground_y = mCoBG_GetBGHeight_Normal(&normal_ground_angle, unit_info);
    f32 column_ground_y;

    column_ground_y = mCoBG_GetBGHeight_Column(pos, unit_info);

    if (normal_ground_y > column_ground_y) {
        if (ground_angle != NULL) {
            *ground_angle = normal_ground_angle;
        }
        return normal_ground_y;
    } else {
        if (ground_angle != NULL) {
            *ground_angle = B_80123FCC_jp;
        }
        return column_ground_y;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/RO_80116464_jp.s")

extern void func_80069354_jp(xyz_t*, Actor*, f32, f32, f32, mCoBG_CheckResult*, mCoBG_ActorInf_c*, s32);
extern u8 D_80103D70_jp[13];

void func_80071064_jp(xyz_t* rev, mCoBG_ActorInf_c* actor_info,
                      Actor* actorx, f32 actor_ground_dist,
                      mCoBG_CheckResult* result, s_xyz* angle,
                      s16 attribute_wall) {
    mCoBG_UnitInfo_c unit_info;
    xyz_t pos;
    f32 ground_y;
    u32 attr;
    u32 next_unit_attr = 0;
    s32 water_flag = FALSE;
    f32 water_y = 0.0f;

    pos.x = actorx->world.pos.x + rev->x;
    pos.y = 0.0f;
    pos.z = actorx->world.pos.z + rev->z;

    mCoBG_Wpos2UnitInfo(&unit_info, pos);
    attr = unit_info.collision->data.unitAttribute;

    if (attr == mCoBG_ATTRIBUTE_63 || (attr >= mCoBG_ATTRIBUTE_BRIDGE_NW && attr <= mCoBG_ATTRIBUTE_62)) {
        if (attribute_wall == FALSE &&
            actor_info->old_in_water == TRUE &&
            attr >= mCoBG_ATTRIBUTE_BRIDGE_NW && attr <= mCoBG_ATTRIBUTE_BRIDGE_S) {
            s32 idx = attr - mCoBG_ATTRIBUTE_BRIDGE_NW;
            s32 flags = D_80103D70_jp[idx];
            xyz_t next_pos;
            s32 i;

            for (i = 0; i < 8; i++) {
                s32 bit = 1 << i;
                if ((flags & bit) != 0) {
                    mCoBG_PlussDirectOffset(&next_pos, pos, i);
                    next_unit_attr =
                        mCoBG_SearchWaterAttributeFrom4Area(next_pos);

                    if (next_unit_attr >= mCoBG_ATTRIBUTE_WATER &&
                        next_unit_attr <= mCoBG_ATTRIBUTE_RIVER_NE) {
                        water_flag = TRUE;
                        water_y = mCoBG_GetWaterHeight_File(
                            pos, "../m_collision_bg.c", 4221);
                    }
                }

                if (water_flag) {
                    actorx->colCheck.colResult.unk5 = next_unit_attr;
                    break;
                }
            }
        } else {
            actorx->colCheck.colResult.unk5 =
                func_80070D28_jp(pos, NULL);
        }
    } else {
        if (attr >= mCoBG_ATTRIBUTE_WATER && attr <= mCoBG_ATTRIBUTE_RIVER_NE) {
            water_flag = TRUE;
            water_y = mCoBG_GetBgY_AngleS_FromWpos(
                          NULL, pos, 0.0f) + 20.0f;
        } else if (attr == mCoBG_ATTRIBUTE_SEA) {
            water_flag = TRUE;
            water_y = 20.0f;
        } else {
            attr = func_80070D28_jp(pos, NULL);
        }

        actorx->colCheck.colResult.unk5 = attr;
    }

    ground_y = mCoBG_GetBGHeight_NormalColumn(&unit_info,
                                              angle, &pos);

    func_80069354_jp(rev, actorx, ground_y, water_y,
                     actor_ground_dist, result, actor_info,
                     water_flag);

    mCoBG_MakeJumpFlag(result, actor_info, rev, ground_y);
}

void mCoBG_InitBgCheckResult(mCoBG_CheckResult* result) {
    result->onGround = FALSE;
    result->unk6 = FALSE;
    result->hitWall = 0;
    result->unk1 = 0;
    result->unk4 = FALSE;
    result->inWater = FALSE;
    result->unk5 = 0;
    result->unk3 = 0;
    result->unk9 = FALSE;
    result->unk10 = FALSE;
    result->unk11 = FALSE;
    result->unk12 = FALSE;
}

void mCoBG_InitBgCheckClass(mCoBG_Check* check) {
    check->wallBottomY = 0.0f;
    check->wallTopY = 0.0f;
    check->groundY = 0.0f;
    check->wallInfo[0].angleY = 0xB6;
    check->wallInfo[1].angleY = 0xB6;
    check->wallInfo[0].type = 2;
    check->wallInfo[1].type = 2;
}

extern s_xyz D_80104310_jp;

f32 mCoBG_GetShadowBgY_AngleS_FromWpos(s_xyz* angle, xyz_t pos, f32 ground_dist) {
    mCoBG_UnitInfo_c unit_info;
    s_xyz ground_angle = D_80104310_jp;
    f32 ground_y;
    u8 height;

    mCoBG_Wpos2UnitInfo(&unit_info, pos);
    if (angle != NULL) {
        *angle = ground_angle;
    }
    height = func_800898F4_jp(unit_info.ut_x, unit_info.ut_z);
    if (unit_info.collision->data.center != height) {
        height = func_800898F4_jp(unit_info.ut_x, unit_info.ut_z);
        ground_y = func_8008907C_jp(unit_info.ut_x, unit_info.ut_z) + height * 10.0f;
        return ground_y - ground_dist;
    }
    return mCoBG_GetBGHeight_Normal(angle, &unit_info) - ground_dist;
}

s16 mCoBG_ActorFearture2CheckRange(mCoBG_ActorInf_c* actor_info) {
    f32 range = actor_info->range;

    if (range <= 40.0f) {
        return 3;
    }

    if (range <= 80.0f) {
        return 5;
    }

    return 7;
}

void mCoBG_MakeActorInf(mCoBG_ActorInf_c* actor_info, Actor* actorx, f32 range, f32 ground_dist, s16 check_type) {
    actor_info->old_in_water = actorx->colCheck.colResult.inWater;
    actor_info->old_on_ground = actorx->colCheck.colResult.onGround;
    mCoBG_InitBgCheckResult(&actorx->colCheck.colResult);
    mCoBG_InitBgCheckClass(&actorx->colCheck);
    actor_info->name = actorx->name;
    actor_info->check_res_p = &actorx->colCheck.colResult;
    mCoBG_GetSpeedByWpos(B_80126D0C_jp, actorx);
    actor_info->range = range;
    actor_info->ground_dist = ground_dist;
    actor_info->old_ground_y = actorx->prevPos.y + ground_dist;
    actor_info->ground_y = actorx->world.pos.y + ground_dist;
    actor_info->ut_count = mCoBG_ActorFearture2CheckRange(actor_info);
    actor_info->wall_height.top = 0.0f;
    actor_info->wall_height.bot = 0.0f;
    actor_info->wall_info[0].angleY = 0xB6;
    actor_info->wall_info[1].angleY = 0xB6;
    actor_info->wall_info[0].type = 2;
    actor_info->wall_info[1].type = 2;
    actor_info->check_type = check_type;
    if ((fabsf(actor_info->speed_xz1[0]) < 0.008f) && (fabsf(actor_info->speed_xz1[1]) < 0.008f)) {
        actor_info->unk64 = 1;
    } else {
        actor_info->unk64 = 0;
    }
}

void mCoBG_GiveRevposToActor(xyz_t* actor_revpos, xyz_t revpos) {
    if (actor_revpos != NULL) {
        *actor_revpos = revpos;
    }
}

#define mCoBG_GetSlopeSlideVector func_8007175C_jp
void mCoBG_GetSlopeSlideVector(xyz_t* vec, xyz_t pos) {
    xyz_t normal;
    xyz_t square;
    f32 length;
    f32 mult;

    mCoBG_GetBgNorm_FromWpos(&normal, pos);
    *vec = normal;
    vec->y *= -1.0f;

    if (vec->x != 0.0f || vec->y != 0.0f ||
        vec->z != 0.0f) {
        square.x = vec->x * vec->x;
        square.y = vec->y * vec->y;
        square.z = vec->z * vec->z;

        length = sqrtf(square.x + square.y + square.z);
        mult = 3.0f / length;

        vec->x *= mult;
        vec->y *= mult * 5.0f;
        vec->z *= mult;
    }
}

f32 mCoBG_GetBgY_AngleS_FromWpos(s_xyz* ground_angle, xyz_t pos, f32 ground_dist) {
    mCoBG_UnitInfo_c ut_info;
    s_xyz normal_ground_angle;
    f32 normal_y;
    f32 column_y;
    f32 move_y;

    if (ground_angle != NULL) {
        *ground_angle = D_80104318_jp;
    }

    mCoBG_Wpos2UnitInfo(&ut_info, pos);
    normal_y = mCoBG_GetBGHeight_Normal(&normal_ground_angle, &ut_info);
    column_y = mCoBG_GetBGHeight_Column(&pos, &ut_info);
    func_8006B664_jp(&move_y, &pos);

    if (ground_angle != NULL && normal_y >= column_y && normal_y >= move_y) {
        *ground_angle = normal_ground_angle;
        return normal_y - ground_dist;
    }

    return MAX(MAX(normal_y, column_y), MAX(normal_y, move_y)) - ground_dist;
}

f32 mCoBG_GetBgY_OnlyCenter_FromWpos(xyz_t pos, f32 ground_dist) {
    f32 y;
    mCoBG_unkStructUnion* collision;
    s32 ux;
    s32 uz;

    mFI_Wpos2UtNum(&ux, &uz, pos);
    collision = mFI_UtNum2UtCol(ux, uz);
    y = 10.0f * collision->data.center;
    return (func_8008907C_jp(ux, uz) + y) - ground_dist;
}

f32 mCoBG_Wpos2BgUtCenterHeight_AddColumn(xyz_t pos) {
    f32 y;
    mCoBG_UnitInfo_c ut_info;
    mCoBG_column_c column;

    mCoBG_Wpos2UnitInfo(&ut_info, pos);
    if (mCoBG_MakeOneColumnCollisionData(&column, &ut_info, FALSE, 0, 0)) {
        return column.height;
    }

    y = 10.0f * ut_info.collision->data.center;
    return func_8008907C_jp(ut_info.ut_x, ut_info.ut_z) + y;
}

f32 mCoBG_GetBgY_OnlyCenter_FromWpos2(xyz_t pos, f32 ground_dist) {
    s32 ux;
    s32 uz;
    u8 height;

    mFI_Wpos2UtNum(&ux, &uz, pos);
    height = func_800898F4_jp(ux, uz);
    return (func_8008907C_jp(ux, uz) + height * 10.0f) - ground_dist;
}

void mCoBG_GetBgNorm_FromWpos(xyz_t* norm, xyz_t wpos) {

    mCoBG_UnitInfo_c ut_info;
    s16 area;

    *norm = D_80104320_jp;
    mCoBG_Wpos2UnitInfo(&ut_info, wpos);
    mCoBG_GetUnitArea(&ut_info, &area);

    switch (ut_info.collision->data.slate_flag) {
        case 0:
            if (
                ut_info.collision->data.center != ut_info.collision->data.top_left ||
                ut_info.collision->data.center != ut_info.collision->data.bot_left ||
                ut_info.collision->data.center != ut_info.collision->data.bot_right ||
                ut_info.collision->data.center != ut_info.collision->data.top_right
            ) {
                mCoBG_GetNormTriangle(norm, NULL, ut_info.collision, area);
                norm->x *= 0.1f;
                norm->y *= 0.1f;
                norm->z *= 0.1f;
            } else {
                mCoBG_SetXyz_t(norm, 0.0f, 100.0f, 0.0f);
            }
            break;
        case 1:
            mCoBG_SetXyz_t(norm, 0.0f, 100.0f, 0.0f);
            break;
        default:
            // this is impossible to hit because slate_flag is only 1 bit
            mCoBG_SetXyz_t(norm, 0.0f, 0.0f, 0.0f);
            break;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80071DB4_jp.s")

s32 mCoBG_CheckPlace_OrgAttr(u32 attr) {
    u8 info = D_8010432C_jp[attr];
    return (info >> 3) & 1;
}

s32 mCoBG_CheckPlace(xyz_t pos) {
    mCoBG_unkStructUnion* col = mFI_GetUnitCol(pos);
    return mCoBG_CheckPlace_OrgAttr(col->data.unitAttribute);
}

s32 mCoBG_UtCheckPlace(s32 ux, s32 uz) {
    mCoBG_unkStructUnion* col = mFI_UtNum2UtCol(ux, uz);
    return mCoBG_CheckPlace_OrgAttr(col->data.unitAttribute);
}

s32 mCoBG_Attribute2CheckPlant(u32 attr, const xyz_t* pos) {
    if ((mFI_GetFieldId() & 0xF000) == 0) {
        u8 info = D_8010432C_jp[attr];
        if (attr == 0x3F) {
            mCoBG_unkStructUnion* col;
            u32 newAttr;
            xyz_t newPos;
            newPos = *pos;
            newPos.z += 40.0f;
            col = mFI_GetUnitCol(newPos);
            newAttr = col->data.unitAttribute;
            return mCoBG_Attribute2CheckPlant(newAttr, &newPos);
        } else {
            u8 plant = info & 7;
            if (plant == 7) {
                return -1;
            }
            return plant;
        }
    }
    return -1;
}

s32 mCoBG_CheckPlant(xyz_t pos) {
    mCoBG_unkStructUnion* collision = mFI_GetUnitCol(pos);
    u32 org_attr = collision->data.unitAttribute;

    return mCoBG_Attribute2CheckPlant(org_attr, &pos);
}

s32 mCoBG_Unit2CheckNpc(s32 ux, s32 uz) {
    mCoBG_unkStructUnion* col = mFI_UtNum2UtCol(ux, uz);
    return mCoBG_Attr2CheckPlaceNpc(col->data.unitAttribute);
}

s32 mCoBG_Wpos2CheckNpc(xyz_t pos) {
    mCoBG_unkStructUnion* col = mFI_GetUnitCol(pos);
    return mCoBG_Attr2CheckPlaceNpc(col->data.unitAttribute);
}

s32 mCoBG_Attr2CheckPoorGround(u32 attr) {
    u8 info = D_8010432C_jp[attr];
    u8 plant = info & 7;
    if (plant == 7 || plant == 0) {
        return TRUE;
    }
    return FALSE;
}

s32 mCoBG_Attr2CheckPlaceNpc(u32 attr) {
    u8 info = D_8010432C_jp[attr & 0x3F];
    return (info >> 4) & 1;
}

s32 mCoBG_UtNum2BgAttr(s32 ux, s32 uz) {
    mCoBG_unkStructUnion* col = mFI_UtNum2UtCol(ux, uz);
    if (col != NULL) {
        return col->data.unitAttribute;
    }
    return mCoBG_ATTRIBUTE_GRASS0;
}

f32 mCoBG_UtNum2UtCenterY(s32 ux, s32 uz) {
    f32 pos_x = (f32)ux;
    f32 pos_z = (f32)uz;
    xyz_t pos;

    pos.x = 40.0f * pos_x + 20.0f;
    pos.y = 0.0f;
    pos.z = 40.0f * pos_z + 20.0f;
    if (uz >= 112) {
        return 40.0f;
    }

    return mCoBG_GetBgY_OnlyCenter_FromWpos(pos, 0.0f);
}

f32 mCoBG_UtNum2UtCenterY_Keep(s32 ux, s32 uz) {
    f32 pos_x = (f32)ux;
    f32 pos_z = (f32)uz;
    xyz_t pos;

    pos.x = 40.0f * pos_x + 20.0f;
    pos.y = 0.0f;
    pos.z = 40.0f * pos_z + 20.0f;
    return mCoBG_GetBgY_OnlyCenter_FromWpos2(pos, 0.0f);
}

u32 mCoBG_Wpos2BgAttribute_Original(xyz_t pos) {
    mCoBG_unkStructUnion* col = mFI_GetUnitCol(pos);
    return col->data.unitAttribute;
}

/* Original 25 normalized packed hole shapes. */
extern mCoBG_unkStructUnion D_8010436C_jp[25];

s32 mCoBG_GetHoleNumber_ClData(mCoBG_unkStructUnion* col) {
    mCoBG_unkStructUnion check_col;
    s32 i;
    u32 min;
    u32 attr;

    attr = col->data.unitAttribute;
    check_col = *col;

    min = mCoBG_GetMinOffset(
        col->data.center,
        col->data.top_left,
        col->data.bot_left,
        col->data.bot_right,
        col->data.top_right);

    check_col.data.center -= min;
    check_col.data.top_left -= min;
    check_col.data.bot_left -= min;
    check_col.data.bot_right -= min;
    check_col.data.top_right -= min;

    for (i = 0; i < 25; i++) {
        if (attr == check_col.raw - D_8010436C_jp[i].raw) {
            return i;
        }
    }

    return -1;
}

s32 func_800727D8_jp(xyz_t pos) {
    mCoBG_unkStructUnion* col = mFI_GetUnitCol(pos);
    return func_80072610_jp(col);
}

s32 func_80072828_jp(s32 bx, s32 bz, s32 ux, s32 uz) {
    mCoBG_unkStructUnion* col = mFI_UtNum2UtCol(bx * 16 + ux, bz * 16 + uz);
    if (col != NULL) {
        return func_80072610_jp(col);
    }
    return -1;
}

s32 mCoBG_CheckHole_OrgAttr(u32 attribute) {
    switch (attribute) {
        case mCoBG_ATTRIBUTE_GRASS0:
        case mCoBG_ATTRIBUTE_GRASS1:
        case mCoBG_ATTRIBUTE_GRASS2:
        case mCoBG_ATTRIBUTE_SOIL0:
        case mCoBG_ATTRIBUTE_SOIL1:
        case mCoBG_ATTRIBUTE_SOIL2:
        case mCoBG_ATTRIBUTE_HOLE:
        case mCoBG_ATTRIBUTE_SAND:
        case mCoBG_ATTRIBUTE_SHALLOW0_NW:
        case mCoBG_ATTRIBUTE_SHALLOW0_NE:
        case mCoBG_ATTRIBUTE_SHALLOW1_S:
        case mCoBG_ATTRIBUTE_BANK_N:
        case mCoBG_ATTRIBUTE_BANK_W:
        case mCoBG_ATTRIBUTE_BANK_E:
        case mCoBG_ATTRIBUTE_BANK_S:
        case mCoBG_ATTRIBUTE_BANK_WN:
        case mCoBG_ATTRIBUTE_BANK_UNK:
        case mCoBG_ATTRIBUTE_61:
        case mCoBG_ATTRIBUTE_62:
            return TRUE;
        default:
            return FALSE;
    }
}

s32 mCoBG_CheckSandHole_ClData(mCoBG_unkStructUnion* col) {
    s32 attribute = col->data.unitAttribute;
    switch (attribute) {
        case mCoBG_ATTRIBUTE_HOLE:
        case mCoBG_ATTRIBUTE_SAND:
        case mCoBG_ATTRIBUTE_SHALLOW0_NW:
        case mCoBG_ATTRIBUTE_SHALLOW0_NE:
        case mCoBG_ATTRIBUTE_SHALLOW1_S:
            return TRUE;
        default:
            return FALSE;
    }
}

s32 func_800728F4_jp(xyz_t* pos) {
    mCoBG_unkStructUnion* col = mFI_GetUnitCol(*pos);
    return mCoBG_CheckSandHole_ClData(col);
}

s32 mCoBG_BnumUnum2SandHole(s32 bx, s32 bz, s32 ux, s32 uz) {
    mCoBG_unkStructUnion* col = mFI_UtNum2UtCol(bx * 16 + ux, bz * 16 + uz);
    if (col != NULL) {
        return mCoBG_CheckSandHole_ClData(col);
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80072990_jp.s")

s32 mCoBG_CheckSkySwing(xyz_t pos) {
    mCoBG_unkStructUnion* col = mFI_GetUnitCol(pos);
    u32 attr = col->data.unitAttribute;

    if (attr >= mCoBG_ATTRIBUTE_WAVE && attr <= mCoBG_ATTRIBUTE_RIVER_NE) {
        return TRUE;
    }

    if (attr == mCoBG_ATTRIBUTE_SEA || attr == mCoBG_ATTRIBUTE_SHALLOW1_NW || attr == mCoBG_ATTRIBUTE_SHALLOW1_NE) {
        return TRUE;
    }

    if (attr >= mCoBG_ATTRIBUTE_BANK_SE && attr <= mCoBG_ATTRIBUTE_62) {
        if (attr >= mCoBG_ATTRIBUTE_CLIFF_S && attr <= mCoBG_ATTRIBUTE_TUNNEL_W_S) {
            return FALSE;
        } else {
            return TRUE;
        }
    }

    return FALSE;
}

f32 mCoBG_GetBgHeightGapBetweenNowDefault(xyz_t pos) {
    return mCoBG_Wpos2BgUtCenterHeight_AddColumn(pos) - mCoBG_GetBgY_OnlyCenter_FromWpos2(pos, 0.0f);
}

s32 mCoBG_ExistHeightGap_KeepAndNow(xyz_t pos) {
    if ((s32)mCoBG_GetBgHeightGapBetweenNowDefault(pos) == 0) {
        return FALSE;
    }
    return TRUE;
}

extern xyz_t D_801043F4_jp;
extern xyz_t D_801043E8_jp;

s32 mCoBG_SearchWaterLimitDistN(xyz_t* water_pos, xyz_t pos, s16 angle, f32 dist_limit, s32 divide) {
    *water_pos = D_801043F4_jp;
    pos.y = 0.0f;
    if (divide >= 1) {
        f32 divide_dist = dist_limit / (f32)divide;
        xyz_t vec = D_801043E8_jp;
        xyz_t search;
        s32 i;

        sMath_RotateY(&vec, angle * 9.587380191e-05f);
        for (i = 0; i <= divide; i++) {
            f32 distance = divide_dist;
            distance *= i;
            search.x = pos.x + distance * vec.x;
            search.y = pos.y + distance * vec.y;
            search.z = pos.z + distance * vec.z;
            if (mCoBG_CheckWaterAttribute(mCoBG_Wpos2Attribute(search, NULL))) {
                *water_pos = search;
                return TRUE;
            }
        }
        return FALSE;
    }
    return FALSE;
}

/* Four orthogonal neighboring-room samples. */
extern xyz_t D_FLT_80104400_jp[4];

s32 func_80072E70_jp(const xyz_t* pos) {
    f32 y = mCoBG_GetBgY_AngleS_FromWpos(NULL, *pos, 0.0f);
    f32 check_y;
    xyz_t check_pos = *pos;
    s32 i;
    s32 result = 0;

    check_pos.y = 0.0f;

    for (i = 0; i < 4; i++) {
        check_pos.x = D_FLT_80104400_jp[i].x + pos->x;
        check_pos.z = D_FLT_80104400_jp[i].z + pos->z;

        check_y = mCoBG_GetBgY_AngleS_FromWpos(
            NULL, check_pos, 0.0f);

        if (check_y <= y) {
            result |= 1 << i;
        }
    }

    return result;
}

f32 mCoBG_GetBalloonGroundY(xyz_t* pos) {
    mCoBG_UnitInfo_c info;
    s_xyz normal_angle;
    f32 normal_y;
    u32 attr;
    s32 bx;
    s32 bz;

    attr = mCoBG_Wpos2Attribute(*pos, NULL);

    if (mFI_Wpos2BlockNum(&bx, &bz, *pos)) {
        u32 block_kind = mFI_BkNum2BlockKind(bx, bz);

        if (block_kind & 0x800) {
            if (mCoBG_CheckWaterAttribute(attr) == TRUE ||
                attr == mCoBG_ATTRIBUTE_WAVE ||
                attr == mCoBG_ATTRIBUTE_SAND ||
                attr == mCoBG_ATTRIBUTE_SEA) {
                return 40.0f;
            }
        }
    }

    mCoBG_Wpos2UnitInfo(&info, *pos);
    normal_y = mCoBG_GetBGHeight_Normal(&normal_angle, &info);

    if (mCoBG_CheckWaterAttribute(attr)) {
        return normal_y + 40.0f;
    }

    return normal_y;
}

s32 mCoBG_CheckAttribute_BallRolling(s16* angle, xyz_t* pos) {
    u32 attr = mCoBG_Wpos2BgAttribute_Original(*pos);

    angle[0] = -1;
    angle[1] = -1;

    if (attr >= mCoBG_ATTRIBUTE_BRIDGE_NW && attr <= mCoBG_ATTRIBUTE_62) {
        s32 i;
        s32 idx = attr - mCoBG_ATTRIBUTE_BRIDGE_NW;
        s32 idx2;

        for (i = 0; i < 2; i++) {
            idx2 = D_80103E04_jp[idx][i];

            if (idx2 != -1) {
                angle[i] = D_80103D84_jp[idx2 & 7].norm_angle + 32768;
            }
        }
    }

    if (angle[0] != -1 || angle[1] != -1) {
        return TRUE;
    }

    return FALSE;
}

f32 func_800731A8_jp(const xyz_t* pos,
                     const xyz_t* startPos,
                     const xyz_t* endPos) {
    f32 cross[2];
    f32 end[2];
    f32 start[2];
    f32 point[2];

    end[0] = endPos->x;
    end[1] = endPos->z;
    start[0] = startPos->x;
    start[1] = startPos->z;
    point[0] = pos->x;
    point[1] = pos->z;

    if (func_80067F50_jp(cross, end, start, point)) {
        f32 dx = end[0] - start[0];
        f32 dz = end[1] - start[1];
        f32 distance = sqrtf(SQ(dx) + SQ(dz));
        f32 crossX = cross[0] - start[0];
        f32 crossZ = cross[1] - start[1];
        f32 crossDistance = sqrtf(SQ(crossX) + SQ(crossZ));
        f32 rate;

        if (!(fabsf(distance) < 0.008f)) {
            rate = crossDistance / distance;
        } else {
            rate = -1.0f;
        }

        if (!mCoBG_RangeCheckLinePoint(start, end, cross)) {
            rate = -1.0f;
        }

        return rate;
    }

    return 1.0f;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/mCoBG_CheckBallRollingArea.s")

f32 mCoBG_Wpos2GroundCheckOnly(const xyz_t* pos, f32 ground_dist) {
    f32 ground_y = mCoBG_GetBgY_AngleS_FromWpos(NULL, *pos, ground_dist);

    if (pos->y < ground_y) {
        return ground_y - pos->y;
    }

    return 0.0f;
}

s32 mCoBG_ExistHeightGap_KeepAndNow_Detail(xyz_t pos) {
    mCoBG_UnitInfo_c info;
    f32 center_height;

    center_height = mCoBG_Wpos2BgUtCenterHeight_AddColumn(pos);
    mCoBG_Wpos2UnitInfo(&info, pos);

    if (!mCoBG_ExistHeightGap_KeepAndNow(pos)) {
        return FALSE;
    }

    if (info.slate_flag) {
        xyz_t center;
        xyz_t vec;
        f32 corner0;
        f32 corner1;

        mFI_Wpos2UtCenterWpos(&center, pos);
        xyz_t_sub(&pos, &center, &vec);

        corner0 = vec.z <= vec.x
                    ? info.rightUp_offset
                    : info.leftDown_offset;

        corner1 = 0.0f <= vec.x + vec.z
                    ? info.rightDown_offset
                    : info.leftUp_offset;

        if (corner0 < center_height ||
            corner1 < center_height) {
            return FALSE;
        }
    }

    return TRUE;
}

s32 mCoBG_Wpos2CheckSlateCol(const xyz_t* pos, s32 check_attr) {
    mCoBG_unkStructUnion* col = mFI_GetUnitCol(*pos);
    u32 attr = col->data.unitAttribute;

    if (col->data.slate_flag) {
        return TRUE;
    }

    if (check_attr) {
        switch (attr) {
            case mCoBG_ATTRIBUTE_BRIDGE_NW:
            case mCoBG_ATTRIBUTE_BRIDGE_END:
            case mCoBG_ATTRIBUTE_BRIDGE_SE:
            case mCoBG_ATTRIBUTE_30:
            case mCoBG_ATTRIBUTE_SHALLOW1_NW:
            case mCoBG_ATTRIBUTE_SHALLOW1_NE:
            case mCoBG_ATTRIBUTE_BANK_SE:
            case mCoBG_ATTRIBUTE_BANK_NE:
            case mCoBG_ATTRIBUTE_BANK_NW:
            case mCoBG_ATTRIBUTE_BANK_SW:
            case mCoBG_ATTRIBUTE_CLIFF_SE:
            case mCoBG_ATTRIBUTE_CLIFF_NE:
            case mCoBG_ATTRIBUTE_CLIFF_NW:
            case mCoBG_ATTRIBUTE_CLIFF_SW:
                return TRUE;
            default:
                return FALSE;
        }
    }
    return FALSE;
}

s32 mCoBG_WoodSoundEffect(const xyz_t* pos) {
    u32 attr = mCoBG_Wpos2BgAttribute_Original(*pos);

    switch (attr) {
        case mCoBG_ATTRIBUTE_WOOD:
        case mCoBG_ATTRIBUTE_BRIDGE_NW:
        case mCoBG_ATTRIBUTE_BRIDGE_END:
        case mCoBG_ATTRIBUTE_BRIDGE_SE:
        case mCoBG_ATTRIBUTE_30:
        case mCoBG_ATTRIBUTE_BRIDGE_C:
            return TRUE;
        default:
            return FALSE;
    }
}

s32 mCoBG_CheckCliffAttr(u32 attr) {
    if (attr >= mCoBG_ATTRIBUTE_CLIFF_S && attr <= mCoBG_ATTRIBUTE_TUNNEL_W_S) {
        return TRUE;
    }

    if (attr == mCoBG_ATTRIBUTE_CLIFF_SE || attr == mCoBG_ATTRIBUTE_CLIFF_NE || attr == mCoBG_ATTRIBUTE_CLIFF_NW || attr == mCoBG_ATTRIBUTE_CLIFF_SW) {
        return TRUE;
    }

    return FALSE;
}

s32 mCoBG_OffsetInRule(s32 value) {
    if (value >= 32) {
        return 31;
    }
    if (value < 0) {
        return 0;
    }
    return value;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80073800_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_800738A4_jp.s")

void mCoBG_Ut2SetPlussOffset(s32 ux, s32 uz, s16 change_ofs, s16 attr) {
    xyz_t pos = D_801044F0_jp;

    if (mFI_UtNum2CenterWpos(&pos, ux, uz)) {
        mCoBG_SetPlussOffset(pos, change_ofs, attr);
    }
}

extern void func_800738A4_jp(s16*, mCoBG_unkStructUnion*);

void mCoBG_SetPlussOffset(xyz_t wpos, s16 change_ofs, s16 attr) {
    s32 ux;
    s32 uz;

    if (mFI_Wpos2UtNum(&ux, &uz, wpos)) {
        mCoBG_unkStructUnion* col = mFI_UtNum2UtCol(ux, uz);
        u8 keep_h = func_800898F4_jp(ux, uz);
        if (keep_h == (u8)col->data.center) {
            func_800738A4_jp(&change_ofs, col);
        } else {
            u32 gap = keep_h - col->data.center;

            col->data.center = (u8)keep_h;
            col->data.top_left += gap;
            col->data.bot_left += gap;
            col->data.bot_right += gap;
            col->data.top_right += gap;
            func_800738A4_jp(&change_ofs, col);
        }
        col->data.center += change_ofs;
        col->data.bot_left += change_ofs;
        col->data.top_left += change_ofs;
        col->data.top_right += change_ofs;
        col->data.bot_right += change_ofs;
        if (attr != mCoBG_ATTRIBUTE_NONE) {
            col->data.unitAttribute = (s16)attr;
        }
    }
}

void mCoBG_SetAttribute(xyz_t pos, s16 attr) {
    mCoBG_unkStructUnion* col;
    s32 ux;
    s32 uz;

    if (mFI_Wpos2UtNum(&ux, &uz, pos)) {
        col = mFI_UtNum2UtCol(ux, uz);
        if (attr != mCoBG_ATTRIBUTE_NONE) {
            col->data.unitAttribute = (s16)attr;
        }
    }
}

void mCoBG_Ut2SetPluss5PointOffset_file(s32 ux, s32 uz, mCoBG_unkStruct2 ofs_data, char* file, s32 line) {
    xyz_t pos = D_801044FC_jp;

    if (mFI_UtNum2CenterWpos(&pos, ux, uz)) {
        mCoBG_SetPluss5PointOffset_file(pos, ofs_data, file, line);
    }
}

void mCoBG_SetPluss5PointOffset_file(
    xyz_t pos, mCoBG_unkStruct2 ofs, char* file, s32 line) {
    s32 ux;
    s32 uz;

    if (mFI_Wpos2UtNum(&ux, &uz, pos)) {
        u8 keep_h = func_800898F4_jp(ux, uz);
        mCoBG_unkStructUnion* col = mFI_UtNum2UtCol(ux, uz);

        if (col->data.center == col->data.top_left &&
            col->data.center == col->data.bot_left &&
            col->data.center == col->data.bot_right &&
            col->data.center == col->data.top_right) {

            col->data.center =
                mCoBG_OffsetInRule(keep_h + ofs.unk1);
            col->data.top_left =
                mCoBG_OffsetInRule(keep_h + ofs.unk2);
            col->data.bot_left =
                mCoBG_OffsetInRule(keep_h + ofs.unk3);
            col->data.bot_right =
                mCoBG_OffsetInRule(keep_h + ofs.unk4);
            col->data.top_right =
                mCoBG_OffsetInRule(keep_h + ofs.unk5);

            col->data.slate_flag = ofs.unk6;

            if (ofs.unk0 != mCoBG_ATTRIBUTE_NONE) {
                col->data.unitAttribute = ofs.unk0;
            }
        } else if (ofs.unk1 == 0 &&
                   ofs.unk2 == 0 &&
                   ofs.unk3 == 0 &&
                   ofs.unk4 == 0 &&
                   ofs.unk5 == 0) {

            if (col->data.slate_flag) {
                col->data.center = keep_h;
                col->data.top_left = keep_h;
                col->data.bot_left = keep_h;
                col->data.bot_right = keep_h;
                col->data.top_right = keep_h;
                col->data.slate_flag = FALSE;
            } else {
                col->data.center = keep_h;
                col->data.top_left = keep_h;
                col->data.bot_left = keep_h;
                col->data.bot_right = keep_h;
                col->data.top_right = keep_h;
            }

            if (ofs.unk0 != mCoBG_ATTRIBUTE_NONE) {
                col->data.unitAttribute = ofs.unk0;
            }
        }
    }
}

typedef struct {
    u8 src;
    u8 dst;
} mCoBG_change_poor_c;

/* Original grass and soil degradation pairs. */
extern mCoBG_change_poor_c D_80104508_jp[4];

s32 mCoBG_Change2PoorAttr(mCoBG_unkStructUnion* col) {
    u8 attr = col->data.unitAttribute;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (attr == D_80104508_jp[i].src) {
            col->data.unitAttribute = D_80104508_jp[i].dst;
            return TRUE;
        }
    }

    return FALSE;
}

void mCoBG_Ut2SetDefaultOffset(s32 ux, s32 uz) {
    mCoBG_Ut2SetPluss5PointOffset_file(ux, uz, D_80104510_jp, RO_801164B4_jp, 511);
}

u32 mCoBG_ChangeBlockBgCheckMode(u32 mode) {
    D_80104518_jp = mode & 1;
    return D_80104518_jp;
}

u32 func_800741F4_jp(void) {
    return D_80104518_jp & 1;
}

xyz_t func_80074208_jp(Actor* actor, f32 range, f32 ground_dist) {
    s32 bx;
    s32 bz;
    xyz_t ret = D_8010451C_jp;

    mCoBG_InitRevpos(&B_FLT_80126CF8_jp.rev_pos);
    mCoBG_GetCurrentCenterPosition(
        &B_FLT_80126CF8_jp.center_pos, actor);
    mCoBG_GetOldCenterPosition(
        &B_FLT_80126CF8_jp.old_center_pos, actor);
    mCoBG_GetSpeedByWpos(
        B_FLT_80126CF8_jp.speed_xz0, actor);

    if (mFI_Wpos2BlockNum(
            &bx, &bz, B_FLT_80126CF8_jp.old_center_pos)) {
        xyz_t block_base = D_80104528_jp;

        mCoBG_SetXyz_t(
            &B_FLT_80126CF8_jp.rev_pos,
            0.0f, 0.0f, 0.0f);

        mFI_BkNum2WposXZ(
            &block_base.x, &block_base.z, bx, bz);

        if (func_800741F4_jp() == 1 &&
            (mFI_BkNum2BlockKind(bx, bz) & 1) != 0) {
            block_base.x += 40.0f;
            block_base.z += 40.0f;

            return func_800743EC_jp(
                actor, &block_base, 560.0f, 560.0f,
                range, ground_dist);
        } else {
            return func_800743EC_jp(
                actor, &block_base, 640.0f, 640.0f,
                range, ground_dist);
        }
    }

    return ret;
}


#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_800743EC_jp.s")

void func_80074648_jp(f32* total, f32* work, f32* direction, f32 dist) {
    work[0] = direction[0] * dist;
    work[1] = direction[1] * dist;
    total[0] += work[0];
    total[1] += work[1];
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80074690_jp.s")

typedef struct CollisionDisplacementXZ { f32 values[2]; } CollisionDisplacementXZ;
extern CollisionDisplacementXZ D_80104548_jp;

void func_80074690_jp(f32*, mCoBG_vec_info_c*, xyz_t, f32);

/* Native position collision correction; original N64 behavior. */
void func_80074860_jp(
    xyz_t* reverse, xyz_t pos, f32 range, f32 groundDist) {
    s32 utX;
    s32 utZ;
    CollisionDisplacementXZ reverseXZ = D_80104548_jp;
    f32 groundY;

    bzero(B_80124780_jp, sizeof(B_80124780_jp));
    bzero(&B_801250E0_jp, sizeof(B_801250E0_jp));

    mCoBG_InitRevpos(reverse);
    mFI_Wpos2UtNum(&utX, &utZ, pos);

    mCoBG_MakeSizeUnitInfo(B_80124780_jp, utX, utZ, 3);

    mCoBG_MakeUnitVector(
        &B_801250E0_jp, B_80124780_jp,
        3, 0, 0, 0, 0);

    func_80074690_jp(
        reverseXZ.values, &B_801250E0_jp, pos, range);

    groundY = mCoBG_GetBgY_AngleS_FromWpos(
        NULL, pos, groundDist);

    if (pos.y < groundY) {
        reverse->y = groundY - pos.y;
    }

    reverse->x = reverseXZ.values[0];
    reverse->z = reverseXZ.values[1];
}

void mCoBG_GetSpeedXZ(f32* delta, xyz_t* start, xyz_t* end) {
    delta[0] = end->x - start->x;
    delta[1] = end->z - start->z;
}

void mCoBG_TransCenter(s32* x, s32* z, f32* speed, s32 ut_count) {

    if (!(fabsf(speed[0]) < 0.008f)) {
        if (speed[0] > 0.0f) {
            (*x) += ut_count >> 1;
        } else {
            (*x) -= ut_count >> 1;
        }
    }

    if (!(fabsf(speed[1]) < 0.008f)) {
        if (speed[1] > 0.0f) {
            (*z) += ut_count >> 1;
        } else {
            (*z) -= ut_count >> 1;
        }
    }
}

s32 mCoBG_UvecInf2PolygonVtx(xyz_t* v0, xyz_t* v1, xyz_t* v2, s32 idx, mCoBG_unit_vec_info_c* unit_vec) {
    switch (idx) {
        case 0:
            if (unit_vec->wall_bounds.start_top != unit_vec->wall_bounds.start_btm) {
                v0->x = unit_vec->start[0];
                v0->y = unit_vec->wall_bounds.start_top;
                v0->z = unit_vec->start[1];

                v1->x = unit_vec->start[0];
                v1->y = unit_vec->wall_bounds.start_btm;
                v1->z = unit_vec->start[1];

                v2->x = unit_vec->end[0];
                v2->y = unit_vec->wall_bounds.end_top;
                v2->z = unit_vec->end[1];
                return TRUE;
            }
            break;
        case 1:
        default:
            if (unit_vec->wall_bounds.end_top != unit_vec->wall_bounds.end_btm) {
                v0->x = unit_vec->end[0];
                v0->y = unit_vec->wall_bounds.end_top;
                v0->z = unit_vec->end[1];

                v1->x = unit_vec->start[0];
                v1->y = unit_vec->wall_bounds.start_btm;
                v1->z = unit_vec->start[1];

                v2->x = unit_vec->end[0];
                v2->y = unit_vec->wall_bounds.end_btm;
                v2->z = unit_vec->end[1];
                return TRUE;
            }
            break;
    }

    return FALSE;
}

s32 mCoBG_GetRevWallPlaneAndVector(xyz_t* rev, mCoBG_unit_vec_info_c* unit_vec, xyz_t start_pos, xyz_t end_pos, f32* start, f32* end) {
    xyz_t rev0 = D_80104550_jp;

    *rev = rev0;
    if (mCoBG_SearchWallFront(start, unit_vec) == TRUE && mCoBG_SearchWallFront(end, unit_vec) == FALSE) {
        xyz_t v0;
        xyz_t v1;
        xyz_t v2;
        xyz_t cross;
        s32 i;

        for (i = 0; i < 2; i++) {
            if (mCoBG_UvecInf2PolygonVtx(&v0, &v1, &v2, i, unit_vec)) {
                if (func_80067954_jp(&cross, v0, v1, v2, start_pos, end_pos)) {
                    rev->x = cross.x - end_pos.x;
                    rev->y = cross.y - end_pos.y;
                    rev->z = cross.z - end_pos.z;
                    return TRUE;
                }
            }
        }
    }

    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80074D88_jp.s")

void mCoBG_GetAreaPolygon(xyz_t* v0, xyz_t* v1, xyz_t* v2, mCoBG_UnitInfo_c* ut_info, s32 area) {
    mCoBG_unkStructUnion* col = ut_info->collision;
    f32 x = ut_info->ut_x * 40.0f;
    f32 z = ut_info->ut_z * 40.0f;
    f32 center_y = col->data.center * 10.0f + ut_info->base_height;

    if (ut_info->slate_flag == FALSE) {
        switch (area) {
            case 0:
                v0->x = x;
                v0->y = ut_info->leftUp_offset;
                v0->z = z;

                v1->x = x + 20.0f;
                v1->y = center_y;
                v1->z = z + 20.0f;

                v2->x = x + 40.0f;
                v2->y = ut_info->rightUp_offset;
                v2->z = z;
                break;
            case 1:
                v0->x = x;
                v0->y = ut_info->leftUp_offset;
                v0->z = z;

                v1->x = x;
                v1->y = ut_info->leftDown_offset;
                v1->z = z + 40.0f;

                v2->x = x + 20.0f;
                v2->y = center_y;
                v2->z = z + 20.0f;
                break;
            case 2:
                v0->x = x + 20.0f;
                v0->y = center_y;
                v0->z = z + 20.0f;

                v1->x = x;
                v1->y = ut_info->leftDown_offset;
                v2->z = z + 40.0f;

                v2->x = x + 40.0f;
                v2->y = ut_info->rightDown_offset;
                v1->z = z + 40.0f;
                break;
            default:
            // case 3:
                v0->x = x + 20.0f;
                v0->y = center_y;
                v0->z = z + 20.0f;

                v1->x = x + 40.0f;
                v1->y = ut_info->rightDown_offset;
                v1->z = z + 40.0f;

                v2->x = x + 40.0f;
                v2->y = ut_info->rightUp_offset;
                v2->z = z;
                break;
        }
    } else {
        switch (area) {
            case 0:
                v0->x = x;
                v0->y = ut_info->leftUp_offset;
                v0->z = z;

                v1->x = x + 20.0f;
                v1->y = center_y;
                v1->z = z + 20.0f;

                v2->x = x + 40.0f;
                v2->y = ut_info->rightUp_offset;
                v2->z = z;

                if (ut_info->leftUp_offset < ut_info->rightUp_offset) {
                    v0->y = v1->y;
                    v2->y = v1->y;
                } else if (ut_info->leftUp_offset > ut_info->rightUp_offset) {
                    v0->y = v2->y;
                    v1->y = v2->y;
                }
                break;
            case 1:
                v0->x = x;
                v0->y = ut_info->leftUp_offset;
                v0->z = z;

                v1->x = x;
                v1->y = ut_info->leftDown_offset;
                v1->z = z + 40.0f;

                v2->x = x + 20.0f;
                v2->y = center_y;
                v2->z = z + 20.0f;

                if (ut_info->leftUp_offset > ut_info->leftDown_offset) {
                    v0->y = v1->y;
                    // @BUG - this should be v2->y = v1->y
                    v0->y = v1->y;

                } else if (ut_info->leftUp_offset < ut_info->leftDown_offset) {
                    v1->y = v0->y;
                    v2->y = v0->y;
                }
                break;
            case 2:
                v0->x = x + 20.0f;
                v0->y = center_y;
                v0->z = z + 20.0f;

                v1->x = x;
                v1->y = ut_info->leftDown_offset;
                v2->z = z + 40.0f;

                v2->x = x + 40.0f;
                v2->y = ut_info->rightDown_offset;
                v1->z = z + 40.0f;

                if (ut_info->leftDown_offset < ut_info->rightDown_offset) {
                    v0->y = v1->y;
                    v2->y = v1->y;
                } else if (ut_info->leftDown_offset > ut_info->rightDown_offset) {
                    v0->y = v2->y;
                    v1->y = v2->y;
                }

                break;
            // case 3:
            default:
                v0->x = x + 20.0f;
                v0->y = center_y;
                v0->z = z + 20.0f;

                v1->x = x + 40.0f;
                v1->y = ut_info->rightDown_offset;
                v1->z = z + 40.0f;

                v2->x = x + 40.0f;
                v2->y = ut_info->rightUp_offset;
                v2->z = z;

                if (ut_info->rightUp_offset < ut_info->rightDown_offset) {
                    v0->y = v2->y;
                    v1->y = v2->y;
                } else if (ut_info->rightUp_offset > ut_info->rightDown_offset) {
                    v0->y = v1->y;
                    v2->y = v1->y;
                }
                break;
        }
    }
}

void mCoBG_GetFlatGroundPolygon(xyz_t* v0, xyz_t* v1, xyz_t* v2, f32 bg_y, f32 x, f32 z, s32 type) {
    xyz_t* ofs = D_FLT_80104568_jp[type];

    v0->x = ofs[0].x + x;
    v0->y = bg_y;
    v0->z = ofs[0].z + z;

    v1->x = ofs[1].x + x;
    v1->y = bg_y;
    v1->z = ofs[1].z + z;

    v2->x = ofs[2].x + x;
    v2->y = bg_y;
    v2->z = ofs[2].z + z;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_800753B8_jp.s")

s32 mCoBG_LineGroundCheck(xyz_t* rev, xyz_t start_pos, xyz_t end_pos) {
    mCoBG_UnitInfo_c* ut_info = B_80124780_jp;
    s32 i;
    xyz_t ground_rev = D_801045BC_jp;

    for (i = 0; i < 9; i++) {
        if (func_800753B8_jp(&ground_rev, ut_info, start_pos, end_pos)) {
            *rev = ground_rev;
            return TRUE;
        }

        ut_info++;
    }

    return FALSE;
}

void mCoBG_MakeLineCheckCollisionData(xyz_t start_pos, xyz_t end_pos) {
    s32 ux;
    s32 uz;
    f32 speed[2];

    mCoBG_GetSpeedXZ(speed, &start_pos, &end_pos);
    mFI_Wpos2UtNum(&ux, &uz, start_pos);
    mCoBG_TransCenter(&ux, &uz, speed, 3);
    mCoBG_MakeSizeUnitInfo(B_80124780_jp, ux, uz, 3);
    mCoBG_MakeUnitVector(&B_801250E0_jp, B_80124780_jp, 3, 0, TRUE, FALSE, FALSE);
}

s32 mCoBG_JudgeStartLineCheck(xyz_t* rev, xyz_t start_pos, xyz_t end_pos) {
    if (rev != NULL) {
        mCoBG_InitRevpos(rev);
    }

    if ((fabsf(start_pos.x - end_pos.x) < 0.008f) && (fabsf(start_pos.y - end_pos.y) < 0.008f) && (fabsf(start_pos.z - end_pos.z) < 0.008f)) {
        return FALSE;
    }

    return TRUE;
}

void mCoBG_SetWallGroundReverse(xyz_t* rev, const xyz_t* wall_rev, const xyz_t* ground_rev, const xyz_t* wall_col_rev, const xyz_t* ground_col_rev) {
    if (rev != NULL) {
        rev->x = wall_rev->x + ground_rev->x + wall_col_rev->x + ground_col_rev->x;
        rev->y = wall_rev->y + ground_rev->y + wall_col_rev->y + ground_col_rev->y;
        rev->z = wall_rev->z + ground_rev->z + wall_col_rev->z + ground_col_rev->z;
    }
}

s32 func_80075B28_jp(xyz_t* rev,
                     xyz_t start_pos, xyz_t end_pos,
                     u16 exclude_start, u16 exclude_end,
                     s32 line_check_type) {
    s32 result = 0;

    bzero(B_80124780_jp, sizeof(B_80124780_jp));
    bzero(&B_801250E0_jp, sizeof(B_801250E0_jp));

    if (mCoBG_JudgeStartLineCheck(
            rev, start_pos, end_pos)) {
        xyz_t wall_rev = D_801045C8_jp;
        xyz_t ground_rev = D_801045D4_jp;
        xyz_t wall_col_rev = D_801045E0_jp;
        xyz_t ground_col_rev = D_801045EC_jp;

        mCoBG_MakeLineCheckCollisionData(
            start_pos, end_pos);

        func_8006D3B0_jp(
            B_801250E0_jp.column,
            &B_801250E0_jp.col_count,
            B_80124780_jp, 3, FALSE,
            exclude_start, exclude_end);

        if (line_check_type & 1) {
            if (func_80074D88_jp(
                    &wall_rev, start_pos, end_pos)) {
                result = 1;
            }

            mCoBG_PlusEqualPos(&end_pos, &wall_rev);

            if (func_8006DA1C_jp(
                    &wall_col_rev,
                    B_801250E0_jp.column,
                    B_801250E0_jp.col_count,
                    &start_pos, &end_pos)) {
                result |= 1;
            }

            mCoBG_PlusEqualPos(
                &end_pos, &wall_col_rev);
        }

        if (line_check_type & 2) {
            if (mCoBG_LineGroundCheck(
                    &ground_rev, start_pos, end_pos)) {
                result |= 2;
            }

            mCoBG_PlusEqualPos(
                &end_pos, &ground_rev);

            if (func_8006DE00_jp(
                    &ground_col_rev,
                    B_801250E0_jp.column,
                    B_801250E0_jp.col_count,
                    &start_pos, &end_pos)) {
                result |= 2;
            }

            mCoBG_PlusEqualPos(
                &end_pos, &ground_col_rev);
        }

        if (line_check_type & 4) {
            if ((end_pos.y <= 21.0f &&
                 start_pos.y >= 19.0f) ||
                (start_pos.y <= 21.0f &&
                 end_pos.y >= 19.0f)) {
                result |= 4;
            }
        }

        mCoBG_SetWallGroundReverse(
            rev, &wall_rev, &ground_rev,
            &wall_col_rev, &ground_col_rev);
    }

    return result;
}


extern u8 D_80103D70_jp[13];
extern u8 D_80103D80_jp[4];

f32 mCoBG_GetWaterHeight_File(xyz_t pos, char* file, s32 line) {
    u32 attr;
    s32 ux;
    s32 uz;
    mCoBG_unkStructUnion* col;
    xyz_t mod_pos = pos;

    mFI_Wpos2UtNum(&ux, &uz, pos);
    col = mFI_UtNum2UtCol(ux, uz);
    attr = col->data.unitAttribute;

    if (attr == mCoBG_ATTRIBUTE_SEA || attr == mCoBG_ATTRIBUTE_SHALLOW1_NW ||
        attr == mCoBG_ATTRIBUTE_SHALLOW1_NE) {
        return 20.0f;
    }
    if (attr >= mCoBG_ATTRIBUTE_WATER && attr <= mCoBG_ATTRIBUTE_RIVER_NE) {
        return mCoBG_GetBgY_AngleS_FromWpos(NULL, pos, 0.0f) + 20.0f;
    }
    if (attr >= mCoBG_ATTRIBUTE_BRIDGE_NW && attr <= mCoBG_ATTRIBUTE_BRIDGE_S) {
        s32 idx = attr - mCoBG_ATTRIBUTE_BRIDGE_NW;
        s32 search = D_80103D70_jp[idx];
        u32 new_attr;
        s32 i;

        for (i = 0; i < 8; i++) {
            s32 bit = 1 << i;
            if ((search & bit) != 0) {
                s32 ux;
                s32 uz;
                mCoBG_unkStructUnion* new_col;

                mCoBG_PlussDirectOffset(&mod_pos, pos, i);
                mFI_Wpos2UtNum(&ux, &uz, mod_pos);
                new_col = mFI_UtNum2UtCol(ux, uz);
                new_attr = new_col->data.unitAttribute;
                if (new_attr >= mCoBG_ATTRIBUTE_WATER && new_attr <= mCoBG_ATTRIBUTE_RIVER_NE) {
                    return mCoBG_GetBgY_AngleS_FromWpos(NULL, mod_pos, 0.0f) + 20.0f;
                }
            }
        }
    } else if (attr >= mCoBG_ATTRIBUTE_BANK_SE && attr <= mCoBG_ATTRIBUTE_BANK_SW) {
        u32 attr2 = mCoBG_Wpos2Attribute(pos, NULL);
        if (attr2 >= mCoBG_ATTRIBUTE_WATER && attr2 <= mCoBG_ATTRIBUTE_RIVER_NE) {
            s32 i;
            u32 new_attr;
            xyz_t new_pos;
            s32 idx = attr - mCoBG_ATTRIBUTE_BANK_SE;
            s32 search = D_80103D80_jp[idx];

            for (i = 0; i < 8; i++) {
                if ((search & (1U << i)) != 0) {
                    f32 water_height;
                    s32 ux;
                    s32 uz;
                    mCoBG_unkStructUnion* new_col;

                    mCoBG_PlussDirectOffset(&new_pos, pos, i);
                    mFI_Wpos2UtNum(&ux, &uz, new_pos);
                    new_col = mFI_UtNum2UtCol(ux, uz);
                    new_attr = new_col->data.unitAttribute;
                    if (new_attr >= mCoBG_ATTRIBUTE_WATER && new_attr <= mCoBG_ATTRIBUTE_RIVER_NE) {
                        water_height = mCoBG_GetBgY_AngleS_FromWpos(NULL, new_pos, 0.0f);
                        return water_height + 20.0f;
                    }
                }
            }
        }
    }
    return -100.0f;
}

s32 mCoBG_CheckWaterAttribute(u32 attr) {
    if (attr == mCoBG_ATTRIBUTE_SEA) {
        return TRUE;
    }
    if (attr >= mCoBG_ATTRIBUTE_WATER && attr <= mCoBG_ATTRIBUTE_RIVER_NE) {
        return TRUE;
    }
    return FALSE;
}

s32 mCoBG_CheckWaterAttribute_OutOfSea(u32 attr) {
    if (attr >= mCoBG_ATTRIBUTE_WATER && attr <= mCoBG_ATTRIBUTE_RIVER_NE) {
        return TRUE;
    }
    return FALSE;
}

void mCoBG_WaveCos2BgCheck(f32 value) {
    D_FLT_801045F8_jp = value;
}

f32 mCoBG_WaveCos(void) {
    return D_FLT_801045F8_jp;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/mCoBG_GetWaterFlow.s")

s32 mCoBG_CheckWaveAttr(u32 attr) {
    if (attr == mCoBG_ATTRIBUTE_WAVE || attr == mCoBG_ATTRIBUTE_SHALLOW1_S ||
        attr == mCoBG_ATTRIBUTE_SHALLOW0_NW || attr == mCoBG_ATTRIBUTE_SHALLOW0_NE) {
        return TRUE;
    }
    return FALSE;
}

s32 func_8007638C_jp(xyz_t* pos) {
    u32 attr = mCoBG_Wpos2BgAttribute_Original(*pos);
    if (attr == mCoBG_ATTRIBUTE_SAND || mCoBG_CheckWaveAttr(attr)) {
        return TRUE;
    }
    return FALSE;
}

void mCoBG_MoveActorWithMoveBg_NotOnMoveBg(Actor* actorx UNUSED) {
    // nothing
}

void mCoBG_MoveActorWithMoveBg_OnMoveBg(Actor* actorx) {
    mCoBG_bg_regist_c* regist = mCoBG_Idx2RegistPointer(actorx->shape.unk_28);

    if (regist != NULL) {
        xyz_t move;
        xyz_t* pos_p = regist->wpos;
        xyz_t* last_pos_p = regist->last_wpos;

        if (pos_p != NULL && last_pos_p != NULL) {
            move.x = pos_p->x - last_pos_p->x;
            move.y = pos_p->y - last_pos_p->y;
            move.z = pos_p->z - last_pos_p->z;

            actorx->world.pos.x += move.x;
            actorx->world.pos.y += move.y;
            actorx->world.pos.z += move.z;
        }
    }
}

void mCoBG_MoveActorWithMoveBg(Actor* actorx) {
    (*D_80104674_jp[actorx->colCheck.colResult.unk6 & 1])(actorx);
}

extern xyz_t D_8010467C_jp;
extern xyz_t func_800743EC_jp(Actor*, const xyz_t*, f32, f32,
                             f32, f32);

void func_800764CC_jp(Actor* actor, f32 range, f32 groundDist) {
    if (actor->name == ACTOR_HOUSE_GOKI) {
        s32 scene = common_data.save.sceneNo;

        if (scene == 20) {
            func_800743EC_jp(actor, &D_8010467C_jp,
                             160.0f, 160.0f, range, groundDist);
        } else if (scene == 21) {
            func_800743EC_jp(actor, &D_8010467C_jp,
                             240.0f, 240.0f, range, groundDist);
        } else if (scene == 22) {
            func_800743EC_jp(actor, &D_8010467C_jp,
                             320.0f, 320.0f, range, groundDist);
        }
    }
}

void mCoBG_BgCheckControll(
    xyz_t* actor_revpos, Actor* actor,
    f32 range, f32 ground_dist,
    s16 attr_wall, s16 rev_type, s16 check_type) {
    s_xyz angle = D_80104688_jp;
    mCoBG_Check prev_check = actor->colCheck;

    mCoBG_MoveActorWithMoveBg(actor);

    mCoBG_InitRevpos(
        &B_FLT_80126CF8_jp.rev_pos);

    mCoBG_GetCurrentCenterPosition(
        &B_FLT_80126CF8_jp.center_pos, actor);

    mCoBG_GetOldCenterPosition(
        &B_FLT_80126CF8_jp.old_center_pos, actor);

    mCoBG_MakeActorInf(
        &B_FLT_80126CF8_jp, actor,
        range, ground_dist, check_type);

    func_80070290_jp(
        actor, &B_FLT_80126CF8_jp,
        attr_wall, &prev_check);

    actor->colCheck.colResult.unk8 =
        B_FLT_80126CF8_jp.unk64;

    func_80071064_jp(
        &B_FLT_80126CF8_jp.rev_pos,
        &B_FLT_80126CF8_jp,
        actor, ground_dist,
        &actor->colCheck.colResult,
        &angle, attr_wall);

    func_8006BD00_jp(
        &B_FLT_80126CF8_jp.rev_pos,
        &B_FLT_80126CF8_jp,
        actor, &actor->colCheck.colResult, &angle);

    func_80069580_jp(
        actor, B_FLT_80126CF8_jp.rev_pos,
        rev_type);

    mCoBG_GiveRevposToActor(
        actor_revpos, B_FLT_80126CF8_jp.rev_pos);

    func_800764CC_jp(actor, range, ground_dist);
}


#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80076778_jp.s")

extern void func_80069580_jp(Actor*, xyz_t, s16);
extern void func_80071064_jp(
    xyz_t*, mCoBG_ActorInf_c*, Actor*, f32,
    mCoBG_CheckResult*, s_xyz*, s16);

extern s_xyz D_80104690_jp;
void func_800768C8_jp(xyz_t* actorRevpos, Actor* actor,
                      f32 range, f32 groundDist, s16 revType) {
    s_xyz angle = D_80104690_jp;

    mCoBG_MoveActorWithMoveBg(actor);
    mCoBG_InitRevpos(&B_FLT_80126CF8_jp.rev_pos);

    mCoBG_GetCurrentCenterPosition(
        &B_FLT_80126CF8_jp.center_pos, actor);
    mCoBG_GetOldCenterPosition(
        &B_FLT_80126CF8_jp.old_center_pos, actor);

    mCoBG_GetSpeedByWpos(
        B_FLT_80126CF8_jp.speed_xz0, actor);

    mCoBG_MakeActorInf(&B_FLT_80126CF8_jp, actor,
                       0.0f, groundDist, 0);

    func_80071064_jp(
        &B_FLT_80126CF8_jp.rev_pos,
        &B_FLT_80126CF8_jp,
        actor, groundDist,
        &actor->colCheck.colResult, &angle, FALSE
    );

    func_80069580_jp(
        actor, B_FLT_80126CF8_jp.rev_pos, revType);

    mCoBG_GiveRevposToActor(
        actorRevpos, B_FLT_80126CF8_jp.rev_pos);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/func_80076A04_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/RO_FLT_80116484_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/RO_801164B4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_collision_bg/RO_801164D4_jp.s")
