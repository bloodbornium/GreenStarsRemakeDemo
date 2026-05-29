void scroll_jrb_dl_MainGeometry_mesh_layer_5_vtx_0() {
	int i = 0;
	int count = 47;
	int width = 32 * 0x20;

	static int currentX = 0;
	int deltaX;
	Vtx *vertices = segmented_to_virtual(jrb_dl_MainGeometry_mesh_layer_5_vtx_0);

	deltaX = (int)(0.10000000149011612 * 0x20) % width;

	if (absi(currentX) > width) {
		deltaX -= (int)(absi(currentX) / width) * width * signum_positive(deltaX);
	}

	for (i = 0; i < count; i++) {
		vertices[i].n.tc[0] += deltaX;
	}
	currentX += deltaX;
}

void scroll_jrb_dl_MainGeometry_001_mesh_layer_5_vtx_0() {
	int i = 0;
	int count = 3;
	int width = 32 * 0x20;

	static int currentX = 0;
	int deltaX;
	Vtx *vertices = segmented_to_virtual(jrb_dl_MainGeometry_001_mesh_layer_5_vtx_0);

	deltaX = (int)(0.10000000149011612 * 0x20) % width;

	if (absi(currentX) > width) {
		deltaX -= (int)(absi(currentX) / width) * width * signum_positive(deltaX);
	}

	for (i = 0; i < count; i++) {
		vertices[i].n.tc[0] += deltaX;
	}
	currentX += deltaX;
}

void scroll_jrb_dl_MainGeometry_002_mesh_layer_5_vtx_0() {
	int i = 0;
	int count = 10;
	int width = 32 * 0x20;

	static int currentX = 0;
	int deltaX;
	Vtx *vertices = segmented_to_virtual(jrb_dl_MainGeometry_002_mesh_layer_5_vtx_0);

	deltaX = (int)(0.10000000149011612 * 0x20) % width;

	if (absi(currentX) > width) {
		deltaX -= (int)(absi(currentX) / width) * width * signum_positive(deltaX);
	}

	for (i = 0; i < count; i++) {
		vertices[i].n.tc[0] += deltaX;
	}
	currentX += deltaX;
}

void scroll_jrb_dl_MainGeometry_003_mesh_layer_5_vtx_0() {
	int i = 0;
	int count = 10;
	int width = 32 * 0x20;

	static int currentX = 0;
	int deltaX;
	Vtx *vertices = segmented_to_virtual(jrb_dl_MainGeometry_003_mesh_layer_5_vtx_0);

	deltaX = (int)(0.10000000149011612 * 0x20) % width;

	if (absi(currentX) > width) {
		deltaX -= (int)(absi(currentX) / width) * width * signum_positive(deltaX);
	}

	for (i = 0; i < count; i++) {
		vertices[i].n.tc[0] += deltaX;
	}
	currentX += deltaX;
}

void scroll_gfx_mat_jrb_dl_WaterTransparent() {
	Gfx *mat = segmented_to_virtual(mat_jrb_dl_WaterTransparent);

	shift_s(mat, 16, PACK_TILESIZE(0, 1));
	shift_t(mat, 16, PACK_TILESIZE(0, 1));

};

void scroll_gfx_mat_jrb_dl_WaterNotTransparent() {
	Gfx *mat = segmented_to_virtual(mat_jrb_dl_WaterNotTransparent);

	shift_s(mat, 16, PACK_TILESIZE(0, 1));
	shift_t(mat, 16, PACK_TILESIZE(0, 1));

};

void scroll_jrb() {
	scroll_jrb_dl_MainGeometry_mesh_layer_5_vtx_0();
	scroll_jrb_dl_MainGeometry_001_mesh_layer_5_vtx_0();
	scroll_jrb_dl_MainGeometry_002_mesh_layer_5_vtx_0();
	scroll_jrb_dl_MainGeometry_003_mesh_layer_5_vtx_0();
	scroll_gfx_mat_jrb_dl_WaterTransparent();
	scroll_gfx_mat_jrb_dl_WaterNotTransparent();
};
