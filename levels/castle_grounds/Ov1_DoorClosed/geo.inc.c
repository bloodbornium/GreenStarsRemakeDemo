#include "src/game/envfx_snow.h"

const GeoLayout Ov1_DoorClosed_geo[] = {
	GEO_NODE_START(),
	GEO_OPEN_NODE(),
		GEO_DISPLAY_LIST(LAYER_OPAQUE, Ov1_DoorClosed_DoorOpen_mesh_layer_1),
		GEO_DISPLAY_LIST(LAYER_OPAQUE, Ov1_DoorClosed_final_revert_mesh_layer_1),
	GEO_CLOSE_NODE(),
	GEO_END(),
};
