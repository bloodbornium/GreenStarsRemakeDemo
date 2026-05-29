#include "levels/castle_grounds/header.h"

#include "levels/castle_grounds/texscroll.inc.c"

#include "levels/castle_grounds/Ov1Waterfall2/texscroll.inc.c"
#include "levels/castle_grounds/Ov1Waterfall1/texscroll.inc.c"
void scroll_textures_castle_grounds() {
	scroll_castle_grounds();
	scroll_castle_grounds_level_geo_Ov1Waterfall2();
	scroll_castle_grounds_level_geo_Ov1Waterfall1();
}
