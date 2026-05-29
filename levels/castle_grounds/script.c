#include <ultra64.h>
#include "sm64.h"
#include "behavior_data.h"
#include "model_ids.h"
#include "seq_ids.h"
#include "dialog_ids.h"
#include "segment_symbols.h"
#include "level_commands.h"

#include "game/level_update.h"

#include "levels/scripts.h"

#include "actors/common1.h"
#include "make_const_nonconst.h"
#include "levels/castle_grounds/header.h"

/* Fast64 begin persistent block [scripts] */
/* Fast64 end persistent block [scripts] */

const LevelScript level_castle_grounds_entry[] = {
	INIT_LEVEL(),
	LOAD_YAY0(0x07, _castle_grounds_segment_7SegmentRomStart, _castle_grounds_segment_7SegmentRomEnd), 
	LOAD_YAY0(0x0A, _bits_skybox_yay0SegmentRomStart, _bits_skybox_yay0SegmentRomEnd), 
	LOAD_YAY0_TEXTURE(0x09, _outside_yay0SegmentRomStart, _outside_yay0SegmentRomEnd), 
	LOAD_YAY0(0x05, _group1_yay0SegmentRomStart, _group1_yay0SegmentRomEnd), 
	LOAD_RAW(0x0C, _group1_geoSegmentRomStart, _group1_geoSegmentRomEnd), 
	LOAD_YAY0(0x06, _group15_yay0SegmentRomStart, _group15_yay0SegmentRomEnd), 
	LOAD_RAW(0x0D, _group15_geoSegmentRomStart, _group15_geoSegmentRomEnd), 
	LOAD_YAY0(0x08, _common0_yay0SegmentRomStart, _common0_yay0SegmentRomEnd), 
	LOAD_RAW(0x0F, _common0_geoSegmentRomStart, _common0_geoSegmentRomEnd), 
	ALLOC_LEVEL_POOL(),
	MARIO(MODEL_MARIO, 0x00000001, bhvMario), 
	JUMP_LINK(script_func_global_1), 
	JUMP_LINK(script_func_global_19_hub), 
	LOAD_MODEL_FROM_GEO(MODEL_LEVEL_GEOMETRY_03, castle_grounds_geo_0006F4), 
	LOAD_MODEL_FROM_GEO(MODEL_CASTLE_GROUNDS_BUBBLY_TREE, bubbly_tree_geo), 
	LOAD_MODEL_FROM_GEO(MODEL_CASTLE_GROUNDS_WARP_PIPE, warp_pipe_geo), 
	LOAD_MODEL_FROM_GEO(MODEL_CASTLE_GROUNDS_CASTLE_DOOR, castle_door_geo), 
	LOAD_MODEL_FROM_GEO(MODEL_CASTLE_GROUNDS_METAL_DOOR, metal_door_geo), 
	LOAD_MODEL_FROM_GEO(MODEL_CASTLE_GROUNDS_VCUTM_GRILL, castle_grounds_geo_00070C), 
	LOAD_MODEL_FROM_GEO(MODEL_CASTLE_GROUNDS_FLAG, castle_grounds_geo_000660), 
	LOAD_MODEL_FROM_GEO(MODEL_CASTLE_GROUNDS_CANNON_GRILL, castle_grounds_geo_000724), 
	/* Fast64 begin persistent block [level commands] */
	/* Fast64 end persistent block [level commands] */

	AREA(1, castle_grounds_area_1),
		WARP_NODE(0x0A, LEVEL_CASTLE_GROUNDS, 0x01, 0x0A, WARP_NO_CHECKPOINT),
		WARP_NODE(0xF0, LEVEL_CASTLE, 0x01, 0x32, WARP_NO_CHECKPOINT),
		WARP_NODE(0xF1, LEVEL_CASTLE_GROUNDS, 0x01, 0x0B, WARP_NO_CHECKPOINT),
		WARP_NODE(0x24, LEVEL_CASTLE_GROUNDS, 0x02, 0x64, WARP_NO_CHECKPOINT),
		INSTANT_WARP(0x02, 0x02, -2700, 300, -500),
		WARP_NODE(0x11, LEVEL_BOB, 0x01, 0x0A, WARP_NO_CHECKPOINT),
		WARP_NODE(0x12, LEVEL_WF, 0x01, 0x0A, WARP_NO_CHECKPOINT),
		WARP_NODE(0x3, LEVEL_JRB, 0x01, 0x0A, WARP_NO_CHECKPOINT),
		WARP_NODE(0x5, LEVEL_BBH, 0x01, 0x0A, WARP_NO_CHECKPOINT),
		WARP_NODE(0x21, LEVEL_BITDW, 0x01, 0x0A, WARP_NO_CHECKPOINT),
		WARP_NODE(0x2C, LEVEL_TOTWC, 0x01, 0x0A, WARP_NO_CHECKPOINT),
		WARP_NODE(0x99, LEVEL_CASTLE_GROUNDS, 0x03, 0x0A, WARP_NO_CHECKPOINT),
		INSTANT_WARP(0x0, 0x02, -1081, -1456, 1269),
		INSTANT_WARP(0x1, 0x03, 0, 0, 0),
		OBJECT(MODEL_BOWSER_LID, -2041, 4879, 88, 0, -12, 0, 0x00000000, bhvBowserLid),
		OBJECT(MODEL_NONE, 2061, 329, 3196, 0, -107, 0, (0x0B << 16), bhvDeathWarp),
		OBJECT(MODEL_NONE, -1491, 4608, 117, 0, 178, 0, (1 << 24) | (0xA1 << 16) | (100 << 8), bhvDeathWarp),
		OBJECT(MODEL_NONE, 2810, 551, 1031, 0, 178, 0, (40 << 24) | (0x81 << 16) | (100 << 8), bhvDeathWarp),
		OBJECT(MODEL_NONE, -2868, 931, -3101, 0, 178, 0, (40 << 24) | (0x82 << 16) | (100 << 8), bhvDeathWarp),
		OBJECT(MODEL_NONE, 1324, 1067, -3198, 0, 153, 0, (40 << 24) | (0x83 << 16) | (100 << 8), bhvDeathWarp),
		OBJECT(MODEL_NONE, 1671, 1456, 485, 0, 0, 0, 0x00000000, bhvOv1Doors),
		OBJECT(MODEL_NONE, -1386, 4608, 121, 0, 178, 0, (1 << 24) | (0xE1 << 16) | (100 << 8), bhvWarpExitCourse),
		OBJECT(MODEL_NONE, 2798, 551, 1379, 0, 178, 0, (1 << 24) | (0xC1 << 16) | (100 << 8), bhvWarpExitCourse),
		OBJECT(MODEL_NONE, -2883, 931, -2688, 0, 178, 0, (1 << 24) | (0xC2 << 16) | (100 << 8), bhvWarpExitCourse),
		OBJECT(MODEL_NONE, 1164, 1067, -2889, 0, 153, 0, (1 << 24) | (0xC3 << 16) | (100 << 8), bhvWarpExitCourse),
		MARIO_POS(0x01, -102, 2442, 329, 3316),
		OBJECT(MODEL_OUTOFORDER, -3412, 2709, 2632, 0, 0, 0, 0x00000000, bhvOutOfOrder),
		OBJECT(MODEL_NONE, -43, 6286, 6934, 0, 0, 0, (100 << 24) | (0x2C << 16), bhvWarp),
		OBJECT(MODEL_OV1_WINGCAP_PLATFORM, 2174, -22, 4810, 0, 0, 0, 0x00000000, bhvWingCapPlatform),
		OBJECT(MODEL_OV1_WINGCAP_PLATFORM, 2174, 350, 5286, 0, 0, 0, 0x00000000, bhvWingCapPlatform),
		OBJECT(MODEL_OV1_WINGCAP_PLATFORM, 1533, 663, 5655, 0, 0, 0, 0x00000000, bhvWingCapPlatform),
		OBJECT(MODEL_OV1_WINGCAP_PLATFORM, 713, 837, 6182, 0, 0, 0, (2 << 16), bhvWingCapPlatform),
		OBJECT(MODEL_OV1_WINGCAP_PLATFORM, -43, 1128, 6934, 0, 0, 0, (1 << 16), bhvWingCapPlatform),
		OBJECT(MODEL_ROCKET_LID, 2709, 1688, -2005, 0, 0, 0, (0x99 << 16) | (27 << 8), bhvLid),
		OBJECT(MODEL_NONE, -1275, 4608, 125, 0, 178, 0, (1 << 24) | (0x61 << 16) | (100 << 8), bhvAirborneStarCollectWarp),
		OBJECT(MODEL_NONE, 2804, 551, 1216, 0, 178, 0, (40 << 24) | (0x41 << 16) | (100 << 8), bhvAirborneStarCollectWarp),
		OBJECT(MODEL_NONE, -2875, 931, -2916, 0, 178, 0, (40 << 24) | (0x42 << 16) | (100 << 8), bhvAirborneStarCollectWarp),
		OBJECT(MODEL_NONE, 1239, 1067, -3034, 0, 153, 0, (40 << 24) | (0x43 << 16) | (100 << 8), bhvAirborneStarCollectWarp),
		OBJECT(MODEL_NONE, 2442, 329, 3316, 0, -107, 0, (0x0A << 16), bhvSpinAirborneWarp),
		OBJECT(MODEL_NONE, 713, 2128, 6182, 0, 0, 0, (0xAC << 16), bhvDeathWarp),
		OBJECT(MODEL_NONE, 713, 2277, 6182, 0, 0, 0, (0xEC << 16), bhvWarpExitCourse),
		OBJECT(MODEL_NONE, 1133, 3834, 49, 0, 0, 0, (20 << 24) | (0x6B << 16), bhvSpinAirborneWarp),
		OBJECT(MODEL_NONE, 713, 1919, 6182, 0, 0, 0, (0x6C << 16), bhvAirborneStarCollectWarp),
		OBJECT(MODEL_NONE, 2819, 351, 263, 0, 0, 0, (40 << 24) | (0x11 << 16), bhvWarp),
		OBJECT(MODEL_NONE, -3014, 837, -4070, 0, 0, 0, (40 << 24) | (0x12 << 16) | (100 << 8), bhvWarp),
		OBJECT(MODEL_NONE, 1784, -17, -4019, 0, 0, 0, (120 << 24) | (0x03 << 16) | (4), bhvWarp),
		OBJECT(MODEL_NONE, -3660, 2556, 2724, 0, 0, 0, (20 << 24) | (0x05 << 16) | (4 << 8), bhvStaticObject),
		OBJECT(MODEL_NONE, -2034, 4610, 83, 0, 0, 0, (15 << 24) | (0x21 << 16) | (15), bhvWarp),
		OBJECT(MODEL_NONE, 1969, 1583, -4746, 0, 0, 0, 0x00000000, bhvOv1Waterfall),
		OBJECT(MODEL_TOAD, 1796, 846, -3127, 0, 0, 0, (2 << 24) | (5 << 16) | (1 << 8), bhvConditionalToad),
		OBJECT(MODEL_TOAD, -3313, 2443, 1607, 0, 0, 0, (3 << 24), bhvConditionalToad),
		OBJECT(MODEL_TOAD, -1637, 4441, -502, 0, -12, 0, (4 << 24), bhvConditionalToad),
		OBJECT(MODEL_WHOMP_TALK, -3298, 729, -2981, 0, 0, 0, (5 << 24), bhvWhompTalk),
		TERRAIN(castle_grounds_area_1_collision),
		MACRO_OBJECTS(castle_grounds_area_1_macro_objs),
		SET_BACKGROUND_MUSIC(0,SEQ_LEVEL_INSIDE_CASTLE),
		TERRAIN_TYPE(TERRAIN_GRASS),
		/* Fast64 begin persistent block [area commands] */
		/* Fast64 end persistent block [area commands] */
	END_AREA(),
	AREA(2, castle_grounds_area_2),
		WARP_NODE(0x04, LEVEL_CCM, 0x01, 0x0A, WARP_NO_CHECKPOINT),
		WARP_NODE(0x25, LEVEL_CASTLE_GROUNDS, 0x01, 0x65, WARP_NO_CHECKPOINT),
		WARP_NODE(0x2B, LEVEL_CASTLE_GROUNDS, 0x01, 0x6B, WARP_NO_CHECKPOINT),
		INSTANT_WARP(0x0, 0x01, 1061, 1766, -1195),
		WARP_NODE(0xF1, LEVEL_CASTLE_GROUNDS, 0x01, 0x0B, WARP_NO_CHECKPOINT),
		INSTANT_WARP(0x01, 0x01, 2700, 0, 500),
		OBJECT(MODEL_TOAD, -1146, 3102, -246, 0, 0, 0, (18 << 24), bhvToadMessage),
		OBJECT(MODEL_NONE, 3208, -394, 433, 0, 0, 0, (10 << 24) | (0x04 << 16), bhvStaticObject),
		OBJECT(MODEL_NONE, -1197, 3988, -321, 0, 90, 0, (20 << 24) | (0x6A << 16), bhvAirborneWarp),
		OBJECT(MODEL_MALON, -682, 1411, -3053, 0, 0, 0, 0x00000000, bhvMalonNpc),
		TERRAIN(castle_grounds_area_2_collision),
		MACRO_OBJECTS(castle_grounds_area_2_macro_objs),
		STOP_MUSIC(0),
		TERRAIN_TYPE(TERRAIN_GRASS),
		/* Fast64 begin persistent block [area commands] */
		/* Fast64 end persistent block [area commands] */
	END_AREA(),
	AREA(3, castle_grounds_area_3),
		WARP_NODE(99, LEVEL_CASTLE_GROUNDS, 0x01, 0x0A, WARP_NO_CHECKPOINT),
		OBJECT(MODEL_TOAD, 4899, 502, -2024, 0, -90, 0, (21 << 24), bhvToadMessage),
		OBJECT(MODEL_NONE, 3264, 747, -2052, 0, 90, 0, (0x0A << 16), bhvAirborneWarp),
		TERRAIN(castle_grounds_area_3_collision),
		MACRO_OBJECTS(castle_grounds_area_3_macro_objs),
		STOP_MUSIC(0),
		TERRAIN_TYPE(TERRAIN_GRASS),
		/* Fast64 begin persistent block [area commands] */
		/* Fast64 end persistent block [area commands] */
	END_AREA(),
	FREE_LEVEL_POOL(),
	MARIO_POS(0x01, -102, 2442, 329, 3316),
	CALL(0, lvl_init_or_update),
	CALL_LOOP(1, lvl_init_or_update),
	CLEAR_LEVEL(),
	SLEEP_BEFORE_EXIT(1),
	EXIT(),
};