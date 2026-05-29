#include "src/game/envfx_snow.h"

const GeoLayout c3_vine_geo[] = {
	GEO_NODE_START(),
	GEO_OPEN_NODE(),
		GEO_DISPLAY_LIST(LAYER_ALPHA, c3_vine_SwingingVine_mesh_layer_4),
		GEO_DISPLAY_LIST(LAYER_ALPHA, c3_vine_final_revert_mesh_layer_4),
	GEO_CLOSE_NODE(),
	GEO_END(),
};
