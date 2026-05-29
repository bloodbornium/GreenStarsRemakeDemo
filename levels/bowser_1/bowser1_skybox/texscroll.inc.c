void scroll_bowser1_skybox_SkyboxBowser1_mesh_vtx_5() {
	int i = 0;
	int count = 24;
	int height = 32 * 0x20;

	static int currentY = 0;
	int deltaY;
	Vtx *vertices = segmented_to_virtual(bowser1_skybox_SkyboxBowser1_mesh_vtx_5);

	deltaY = (int)(-0.30000001192092896 * 0x20) % height;

	if (absi(currentY) > height) {
		deltaY -= (int)(absi(currentY) / height) * height * signum_positive(deltaY);
	}

	for (i = 0; i < count; i++) {
		vertices[i].n.tc[1] += deltaY;
	}
	currentY += deltaY;
}

void scroll_bowser_1_level_dl_bowser1_skybox() {
	scroll_bowser1_skybox_SkyboxBowser1_mesh_vtx_5();
};
