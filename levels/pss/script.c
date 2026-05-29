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
#include "levels/pss/header.h"

/* Fast64 begin persistent block [scripts] */
/* Fast64 end persistent block [scripts] */

const LevelScript level_pss_entry[] = {
	INIT_LEVEL(),
	LOAD_YAY0(0x07, _pss_segment_7SegmentRomStart, _pss_segment_7SegmentRomEnd), 
	LOAD_YAY0_TEXTURE(0x09, _mountain_yay0SegmentRomStart, _mountain_yay0SegmentRomEnd), 
	LOAD_YAY0(0x05, _group8_yay0SegmentRomStart, _group8_yay0SegmentRomEnd), 
	LOAD_RAW(0x0C, _group8_geoSegmentRomStart, _group8_geoSegmentRomEnd), 
	LOAD_YAY0(0x08, _common0_yay0SegmentRomStart, _common0_yay0SegmentRomEnd), 
	LOAD_RAW(0x0F, _common0_geoSegmentRomStart, _common0_geoSegmentRomEnd), 
	LOAD_YAY0(0x0A, _bbh_skybox_yay0SegmentRomStart, _bbh_skybox_yay0SegmentRomEnd), 
	ALLOC_LEVEL_POOL(),
	MARIO(MODEL_MARIO, 0x00000001, bhvMario), 
	JUMP_LINK(script_func_global_1), 
	JUMP_LINK(script_func_global_9), 
	LOAD_MODEL_FROM_GEO(MODEL_CASTLE_GROUNDS_WARP_PIPE, warp_pipe_geo), 
	/* Fast64 begin persistent block [level commands] */
	/* Fast64 end persistent block [level commands] */

	AREA(1, pss_area_1),
		WARP_NODE(0xF0, LEVEL_PSS, 0x01, 0x0F, WARP_NO_CHECKPOINT),
		WARP_NODE(0xF1, LEVEL_PSS, 0x01, 0x1F, WARP_NO_CHECKPOINT),
		WARP_NODE(0x01, LEVEL_BOB, 0x01, 0x0A, WARP_NO_CHECKPOINT),
		WARP_NODE(0x02, LEVEL_WF, 0x01, 0x0A, WARP_NO_CHECKPOINT),
		WARP_NODE(0x03, LEVEL_JRB, 0x01, 0x0A, WARP_NO_CHECKPOINT),
		WARP_NODE(0x04, LEVEL_CCM, 0x01, 0x0A, WARP_NO_CHECKPOINT),
		WARP_NODE(0x05, LEVEL_BBH, 0x01, 0x0A, WARP_NO_CHECKPOINT),
		WARP_NODE(0x21, LEVEL_BITDW, 0x01, 0x0A, WARP_NO_CHECKPOINT),
		WARP_NODE(0x24, LEVEL_CASTLE_GROUNDS, 0x02, 0x0A, WARP_NO_CHECKPOINT),
		WARP_NODE(0x2A, LEVEL_TOTWC, 0x01, 0x0A, WARP_NO_CHECKPOINT),
		WARP_NODE(0x20, LEVEL_CASTLE_GROUNDS, 0x01, 0x0A, WARP_NO_CHECKPOINT),
		INSTANT_WARP(0x0, 0x02, -684, -327, 0),
		WARP_NODE(0x25, LEVEL_BOWSER_1, 0x01, 0x0A, WARP_NO_CHECKPOINT),
		WARP_NODE(0xA0, LEVEL_PSS, 0x02, 0xA3, WARP_NO_CHECKPOINT),
		OBJECT(MODEL_NONE, 503, 437, -24, 0, 0, 0, (0x1F << 16), bhvAirborneDeathWarp),
		MARIO_POS(0x01, -180, -117, 159, 1995),
		OBJECT(MODEL_NONE, -117, 167, 1995, 0, -180, 0, (0x0A << 16), bhvSpinAirborneWarp),
		OBJECT(MODEL_NONE, -492, 437, -24, 0, 0, 0, (0x0F << 16), bhvAirborneStarCollectWarp),
		OBJECT(MODEL_NONE, 1683, 327, 3664, 0, -180, 0, (0xA0 << 16), bhvWarp),
		OBJECT(MODEL_NONE, 998, 270, 3664, 0, -180, 0, (0xA2 << 16), bhvSpinAirborneWarp),
		OBJECT(MODEL_NONE, -1485, 375, -4532, 0, 0, 0, (50 << 24) | (0x3 << 16), bhvWarp),
		OBJECT(MODEL_NONE, -637, 375, -4532, 0, 0, 0, (100 << 24) | (0x3 << 16), bhvWarp),
		OBJECT(MODEL_NONE, 1596, 375, -4532, 0, 0, 0, (30 << 24) | (0x3 << 16) | (100 << 8), bhvWarp),
		OBJECT(MODEL_NONE, 1596, 217, -2763, 0, 0, 0, (20 << 24) | (0x3 << 16), bhvWarp),
		OBJECT(MODEL_NONE, -163, 217, -2763, 0, 0, 0, (50 << 24) | (0x3 << 16), bhvWarp),
		OBJECT(MODEL_NONE, -1838, 217, -3023, 0, 0, 0, (35 << 24) | (0x3 << 16), bhvWarp),
		OBJECT(MODEL_CASTLE_GROUNDS_WARP_PIPE, -133, 0, 1087, 0, 0, 0, (0x21 << 16), bhvWarpPipe),
		OBJECT(MODEL_CASTLE_GROUNDS_WARP_PIPE, 1001, 0, 1087, 0, 0, 0, (0x25 << 16), bhvWarpPipe),
		OBJECT(MODEL_CASTLE_GROUNDS_WARP_PIPE, 464, 0, -1146, 0, 0, 0, (0x1 << 16), bhvWarpPipe),
		OBJECT(MODEL_CASTLE_GROUNDS_WARP_PIPE, 1049, 0, -1146, 0, 0, 0, (0x2 << 16), bhvWarpPipe),
		OBJECT(MODEL_CASTLE_GROUNDS_WARP_PIPE, -666, 0, -1146, 0, 0, 0, (0x3 << 16), bhvWarpPipe),
		OBJECT(MODEL_CASTLE_GROUNDS_WARP_PIPE, -1234, 0, -1146, 0, 0, 0, (0x4 << 16), bhvWarpPipe),
		OBJECT(MODEL_CASTLE_GROUNDS_WARP_PIPE, 476, 0, 1087, 0, 0, 0, (0x5 << 16), bhvWarpPipe),
		OBJECT(MODEL_CASTLE_GROUNDS_WARP_PIPE, 1587, 0, -1146, 0, 0, 0, (0x24 << 16), bhvWarpPipe),
		OBJECT(MODEL_CASTLE_GROUNDS_WARP_PIPE, -86, 0, -1146, 0, 0, 0, (0x20 << 16), bhvWarpPipe),
		OBJECT(MODEL_CASTLE_GROUNDS_WARP_PIPE, -655, 0, 1087, 0, 0, 0, (0x2A << 16), bhvWarpPipe),
		TERRAIN(pss_area_1_collision),
		MACRO_OBJECTS(pss_area_1_macro_objs),
		STOP_MUSIC(0),
		TERRAIN_TYPE(TERRAIN_GRASS),
		/* Fast64 begin persistent block [area commands] */
		/* Fast64 end persistent block [area commands] */
	END_AREA(),
	AREA(2, pss_area_2),
		WARP_NODE(0xF0, LEVEL_PSS, 0x01, 0x0F, WARP_NO_CHECKPOINT),
		WARP_NODE(0xF1, LEVEL_PSS, 0x01, 0x1F, WARP_NO_CHECKPOINT),
		WARP_NODE(0x01, LEVEL_BOB, 0x01, 0x0A, WARP_NO_CHECKPOINT),
		WARP_NODE(0x02, LEVEL_WF, 0x01, 0x0A, WARP_NO_CHECKPOINT),
		WARP_NODE(0x03, LEVEL_JRB, 0x01, 0x0A, WARP_NO_CHECKPOINT),
		WARP_NODE(0x04, LEVEL_CCM, 0x01, 0x0A, WARP_NO_CHECKPOINT),
		WARP_NODE(0x05, LEVEL_BBH, 0x01, 0x0A, WARP_NO_CHECKPOINT),
		WARP_NODE(0x21, LEVEL_BITDW, 0x01, 0x0A, WARP_NO_CHECKPOINT),
		WARP_NODE(0x24, LEVEL_CASTLE_GROUNDS, 0x02, 0x0A, WARP_NO_CHECKPOINT),
		WARP_NODE(0x2A, LEVEL_TOTWC, 0x01, 0x0A, WARP_NO_CHECKPOINT),
		WARP_NODE(0x20, LEVEL_CASTLE_GROUNDS, 0x01, 0x0A, WARP_NO_CHECKPOINT),
		INSTANT_WARP(0x0, 0x01, -674, 103, 0),
		WARP_NODE(0x25, LEVEL_BOWSER_1, 0x01, 0x0A, WARP_NO_CHECKPOINT),
		WARP_NODE(0xA2, LEVEL_PSS, 0x01, 0xA1, WARP_NO_CHECKPOINT),
		MARIO_POS(0x01, -180, -117, 159, 1995),
		OBJECT(MODEL_NONE, -117, 167, 1995, 0, -180, 0, (0x0A << 16), bhvSpinAirborneWarp),
		OBJECT(MODEL_NONE, 1672, 167, 3664, 0, -180, 0, (0xA1 << 16), bhvWarp),
		OBJECT(MODEL_NONE, 998, 0, 3664, 0, -180, 0, (0xA3 << 16), bhvSpinAirborneWarp),
		TERRAIN(pss_area_2_collision),
		MACRO_OBJECTS(pss_area_2_macro_objs),
		STOP_MUSIC(0),
		TERRAIN_TYPE(TERRAIN_GRASS),
		/* Fast64 begin persistent block [area commands] */
		/* Fast64 end persistent block [area commands] */
	END_AREA(),
	FREE_LEVEL_POOL(),
	MARIO_POS(0x01, -180, -117, 159, 1995),
	CALL(0, lvl_init_or_update),
	CALL_LOOP(1, lvl_init_or_update),
	CLEAR_LEVEL(),
	SLEEP_BEFORE_EXIT(1),
	EXIT(),
};