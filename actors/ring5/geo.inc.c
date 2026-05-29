#include "src/game/envfx_snow.h"

const GeoLayout ring5_geo[] = {
	GEO_NODE_START(),
	GEO_OPEN_NODE(),
		GEO_DISPLAY_LIST(LAYER_TRANSPARENT, ring5_Torus_mesh_layer_5),
	GEO_CLOSE_NODE(),
	GEO_END(),
};
