#include "src/game/envfx_snow.h"

const GeoLayout c1_mill_geo[] = {
	GEO_NODE_START(),
	GEO_OPEN_NODE(),
		GEO_DISPLAY_LIST(LAYER_OPAQUE, c1_mill_WING_mesh_layer_1),
		GEO_DISPLAY_LIST(LAYER_ALPHA, c1_mill_WING_mesh_layer_4),
	GEO_CLOSE_NODE(),
	GEO_END(),
};
