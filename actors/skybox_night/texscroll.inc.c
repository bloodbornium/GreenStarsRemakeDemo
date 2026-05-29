void scroll_skybox_night_SkyboxNight_mesh_vtx_1() {
	int i = 0;
	int count = 32;
	int width = 32 * 0x20;

	static int currentX = 0;
	int deltaX;
	Vtx *vertices = segmented_to_virtual(skybox_night_SkyboxNight_mesh_vtx_1);

	deltaX = (int)(0.05000000074505806 * 0x20) % width;

	if (absi(currentX) > width) {
		deltaX -= (int)(absi(currentX) / width) * width * signum_positive(deltaX);
	}

	for (i = 0; i < count; i++) {
		vertices[i].n.tc[0] += deltaX;
	}
	currentX += deltaX;
}

void scroll_actor_dl_skybox_night() {
	scroll_skybox_night_SkyboxNight_mesh_vtx_1();
};
