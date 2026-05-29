#include "src/game/envfx_snow.h"

const GeoLayout bowser1_powerballTransparent_geo[] = {
	GEO_CULLING_RADIUS(6000),
	GEO_OPEN_NODE(),
		GEO_ASM(GEO_TRANSPARENCY_MODE_NORMAL, geo_update_layer_transparency),
		GEO_DISPLAY_LIST(LAYER_TRANSPARENT, bowser1_powerballTransparent_PowerBall_mesh_layer_5),
		GEO_DISPLAY_LIST(LAYER_TRANSPARENT, bowser1_powerballTransparent_final_revert_mesh_layer_5),
	GEO_CLOSE_NODE(),
	GEO_END(),
};
