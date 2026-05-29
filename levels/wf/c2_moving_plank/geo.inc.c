#include "src/game/envfx_snow.h"

const GeoLayout c2_moving_plank_geo[] = {
	GEO_NODE_START(),
	GEO_OPEN_NODE(),
		GEO_DISPLAY_LIST(LAYER_OPAQUE, c2_moving_plank_MovingPlank_mesh_layer_1),
	GEO_CLOSE_NODE(),
	GEO_END(),
};
