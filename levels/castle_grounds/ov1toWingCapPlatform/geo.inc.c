#include "src/game/envfx_snow.h"

const GeoLayout ov1toWingCapPlatform_geo[] = {
	GEO_NODE_START(),
	GEO_OPEN_NODE(),
		GEO_DISPLAY_LIST(LAYER_OPAQUE, ov1toWingCapPlatform_Cylinder_mesh_layer_1),
		GEO_DISPLAY_LIST(LAYER_OPAQUE, ov1toWingCapPlatform_final_revert_mesh_layer_1),
	GEO_CLOSE_NODE(),
	GEO_END(),
};
