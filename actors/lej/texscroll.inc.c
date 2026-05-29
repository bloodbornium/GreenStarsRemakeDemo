void scroll_lej_Lej_mesh_layer_5_vtx_0() {
	int i = 0;
	int count = 37;
	int width = 32 * 0x20;

	static int currentX = 0;
	int deltaX;
	Vtx *vertices = segmented_to_virtual(lej_Lej_mesh_layer_5_vtx_0);

	deltaX = (int)(2.0 * 0x20) % width;

	if (absi(currentX) > width) {
		deltaX -= (int)(absi(currentX) / width) * width * signum_positive(deltaX);
	}

	for (i = 0; i < count; i++) {
		vertices[i].n.tc[0] += deltaX;
	}
	currentX += deltaX;
}

void scroll_actor_geo_lej() {
	scroll_lej_Lej_mesh_layer_5_vtx_0();
};
