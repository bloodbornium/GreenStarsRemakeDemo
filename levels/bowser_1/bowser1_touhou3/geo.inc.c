#include "src/game/envfx_snow.h"

const GeoLayout bowser1_touhou3_geo[] = {
	GEO_CULLING_RADIUS(6000),
	GEO_OPEN_NODE(),
		GEO_ASM(GEO_TRANSPARENCY_MODE_DECAL, geo_update_layer_transparency),
		GEO_DISPLAY_LIST(LAYER_TRANSPARENT_DECAL, bowser1_touhou3_TouHouAttack3_mesh_layer_6),
		GEO_DISPLAY_LIST(LAYER_TRANSPARENT_DECAL, bowser1_touhou3_final_revert_mesh_layer_6),
	GEO_CLOSE_NODE(),
	GEO_END(),
};
