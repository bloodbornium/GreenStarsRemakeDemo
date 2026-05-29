void scroll_gfx_mat_totwc_dl_cloud_layer1() {
	Gfx *mat = segmented_to_virtual(mat_totwc_dl_cloud_layer1);

	shift_s(mat, 16, PACK_TILESIZE(0, 1));
	shift_t(mat, 16, PACK_TILESIZE(0, 1));

};

void scroll_totwc() {
	scroll_gfx_mat_totwc_dl_cloud_layer1();
};
