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
#include "levels/totwc/header.h"

/* Fast64 begin persistent block [scripts] */
/* Fast64 end persistent block [scripts] */

const LevelScript level_totwc_entry[] = {
	INIT_LEVEL(),
	LOAD_MIO0(0x07, _totwc_segment_7SegmentRomStart, _totwc_segment_7SegmentRomEnd), 
	LOAD_MIO0(0x0A, _clouds_skybox_mio0SegmentRomStart, _clouds_skybox_mio0SegmentRomEnd), 
	LOAD_YAY0_TEXTURE(0x09, _sky_yay0SegmentRomStart, _sky_yay0SegmentRomEnd), 
	LOAD_YAY0(0x05, _group8_yay0SegmentRomStart, _group8_yay0SegmentRomEnd), 
	LOAD_RAW(0x0C, _group8_geoSegmentRomStart, _group8_geoSegmentRomEnd), 
	LOAD_YAY0(0x08, _common0_yay0SegmentRomStart, _common0_yay0SegmentRomEnd), 
	LOAD_RAW(0x0F, _common0_geoSegmentRomStart, _common0_geoSegmentRomEnd), 
	ALLOC_LEVEL_POOL(),
	MARIO(MODEL_MARIO, 0x00000001, bhvMario), 
	JUMP_LINK(script_func_global_1), 
	JUMP_LINK(script_func_global_wing_cap), 
	LOAD_MODEL_FROM_GEO(MODEL_LEVEL_GEOMETRY_03, totwc_geo_000160), 
	/* Fast64 begin persistent block [level commands] */
	/* Fast64 end persistent block [level commands] */

	AREA(1, totwc_area_1),
		WARP_NODE(0x0A, LEVEL_BOB, 0x01, 0x0A, WARP_NO_CHECKPOINT),
		WARP_NODE(0xF0, LEVEL_CASTLE_GROUNDS, 0x01, 0x6C, WARP_NO_CHECKPOINT),
		WARP_NODE(0xF1, LEVEL_CASTLE_GROUNDS, 0x01, 0xAC, WARP_NO_CHECKPOINT),
		WARP_NODE(0xFB, LEVEL_CASTLE_GROUNDS, 0x01, 0xEC, WARP_NO_CHECKPOINT),
		OBJECT(MODEL_NONE, 9856, 4535, 1921, 0, 116, 0, (0 << 16), bhvAnimCoordinator),
		OBJECT(MODEL_CAP_SWITCH, 13138, 4435, -743, 0, -70, 0, 0x00000000, bhvCapSwitch),
		OBJECT(MODEL_CHUCKYA, 3215, 1770, -994, 0, 100, 0, 0x00000000, bhvChuckya),
		OBJECT(MODEL_CHUCKYA, -1569, 2432, 4112, 0, 100, 0, 0x00000000, bhvChuckya),
		OBJECT(MODEL_CHUCKYA, 749, 1878, -3245, 0, 100, 0, 0x00000000, bhvChuckya),
		OBJECT(MODEL_CLOUD_PLATFORM, 11742, 2628, 4301, 0, 0, 0, (80 << 16) | (80 << 8), bhvCloudPlatform),
		OBJECT(MODEL_NONE, 7948, 2065, 1936, 0, -42, 0, (2 << 16), bhvCoinFormation),
		OBJECT(MODEL_NONE, 828, 2669, 4137, 0, 82, 0, (3 << 16), bhvCoinFormation),
		OBJECT(MODEL_NONE, 4750, 2589, 3450, 0, 116, 0, (3 << 16), bhvCoinFormation),
		OBJECT(MODEL_NONE, 7986, 2207, 2150, 0, 100, 0, 0x00000000, bhvGoombaTripletSpawner),
		OBJECT(MODEL_NONE, 7940, 4221, -5241, 0, -42, 0, (0xF0 << 16), bhvCannon),
		MARIO_POS(0x01, 0, -1844, 500, -145),
		OBJECT(MODEL_RED_COIN, -1478, 2275, 3801, 0, 116, 0, 0x00000000, bhvRedCoin),
		OBJECT(MODEL_RED_COIN, -1605, 2275, -4385, 0, 116, 0, 0x00000000, bhvRedCoin),
		OBJECT(MODEL_RED_COIN, 12435, 4535, 649, 0, 116, 0, 0x00000000, bhvRedCoin),
		OBJECT(MODEL_RED_COIN, 985, 1972, -3207, 0, 116, 0, 0x00000000, bhvRedCoin),
		OBJECT(MODEL_RED_COIN, 10949, 3830, 3511, 0, 116, 0, 0x00000000, bhvRedCoin),
		OBJECT(MODEL_RED_COIN, 828, 2832, 4137, 0, 116, 0, 0x00000000, bhvRedCoin),
		OBJECT(MODEL_RED_COIN, 4750, 2695, 3450, 0, 116, 0, 0x00000000, bhvRedCoin),
		OBJECT(MODEL_RED_COIN, 7947, 2207, 1935, 0, 100, 0, 0x00000000, bhvRedCoin),
		OBJECT(MODEL_NONE, 12387, 4877, -556, 0, -70, 0, (0 << 24) | (8 << 16) | (1 << 8), bhvHiddenRedCoinStar),
		OBJECT(MODEL_STAR, 2379, 9131, 12867, 0, -70, 0, (1 << 24), bhvStar),
		OBJECT(MODEL_NONE, -1844, 500, -145, 0, 0, 0, (0x0A << 16), bhvSpinAirborneWarp),
		OBJECT(MODEL_EXCLAMATION_BOX, 11325, 4712, -829, 0, 0, 0, 0x00000000, bhvExclamationBox),
		OBJECT(MODEL_EXCLAMATION_BOX, -1969, 579, -1095, 0, 0, 0, 0x00000000, bhvExclamationBox),
		OBJECT(MODEL_EXCLAMATION_BOX, -1420, 2675, -4540, 0, 0, 0, 0x00000000, bhvExclamationBox),
		TERRAIN(totwc_area_1_collision),
		MACRO_OBJECTS(totwc_area_1_macro_objs),
		SET_BACKGROUND_MUSIC(0x00, SEQ_WINGCAP_LEVEL),
		TERRAIN_TYPE(TERRAIN_GRASS),
		/* Fast64 begin persistent block [area commands] */
		/* Fast64 end persistent block [area commands] */
	END_AREA(),
	FREE_LEVEL_POOL(),
	MARIO_POS(0x01, 0, -1844, 500, -145),
	CALL(0, lvl_init_or_update),
	CALL_LOOP(1, lvl_init_or_update),
	CLEAR_LEVEL(),
	SLEEP_BEFORE_EXIT(1),
	EXIT(),
};