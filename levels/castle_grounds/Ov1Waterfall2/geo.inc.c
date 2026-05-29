#include "src/game/envfx_snow.h"

const GeoLayout Ov1Waterfall2_geo[] = {
	GEO_CULLING_RADIUS(3000),
	GEO_OPEN_NODE(),
		GEO_DISPLAY_LIST(LAYER_TRANSPARENT, Ov1Waterfall2_WaterFall_mesh_layer_5),
	GEO_CLOSE_NODE(),
	GEO_END(),
};
