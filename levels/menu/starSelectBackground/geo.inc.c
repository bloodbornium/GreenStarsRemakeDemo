#include "src/game/envfx_snow.h"

const GeoLayout starSelectBackground_geo[] = {
	GEO_NODE_START(),
	GEO_OPEN_NODE(),
		GEO_DISPLAY_LIST(LAYER_FORCE, starSelectBackground_SkyboxNight_mesh_layer_0_with_revert),
		GEO_DISPLAY_LIST(LAYER_OPAQUE, starSelectBackground_SkyboxNight_mesh_layer_1_with_revert),
		GEO_DISPLAY_LIST(LAYER_TRANSPARENT, starSelectBackground_SkyboxNight_mesh_layer_5_with_revert),
	GEO_CLOSE_NODE(),
	GEO_END(),
};
