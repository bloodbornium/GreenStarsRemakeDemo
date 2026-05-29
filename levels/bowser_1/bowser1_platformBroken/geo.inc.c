#include "src/game/envfx_snow.h"

const GeoLayout bowser1_platformBroken_geo[] = {
	GEO_CULLING_RADIUS(6000),
	GEO_OPEN_NODE(),
		GEO_DISPLAY_LIST(LAYER_OPAQUE, bowser1_platformBroken_PlatformaBroken_mesh_layer_1),
		GEO_DISPLAY_LIST(LAYER_OPAQUE, bowser1_platformBroken_final_revert_mesh_layer_1),
	GEO_CLOSE_NODE(),
	GEO_END(),
};
