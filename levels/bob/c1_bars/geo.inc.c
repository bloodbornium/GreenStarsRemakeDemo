#include "src/game/envfx_snow.h"

const GeoLayout c1_bars_geo[] = {
	GEO_NODE_START(),
	GEO_OPEN_NODE(),
		GEO_DISPLAY_LIST(LAYER_OPAQUE, c1_bars_TimedBars_mesh_layer_1),
		GEO_DISPLAY_LIST(LAYER_TRANSPARENT, c1_bars_TimedBars_mesh_layer_5),
	GEO_CLOSE_NODE(),
	GEO_END(),
};
