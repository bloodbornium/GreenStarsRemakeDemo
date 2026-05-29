#include <ultra64.h>
#include "sm64.h"
#include "surface_terrains.h"
#include "geo_commands.h"

#include "make_const_nonconst.h"

// Note: This bin does not use bin IDs, unlike the other segmented bins.
#include "mario/model.inc.c"

#include "bubble/model.inc.c"

#include "walk_smoke/model.inc.c"

#include "burn_smoke/model.inc.c"

#include "small_water_splash/model.inc.c"

#include "water_wave/model.inc.c"

#include "sparkle/model.inc.c"

#include "water_splash/model.inc.c"

#include "white_particle_small/model.inc.c"

#include "sparkle_animation/model.inc.c"

#ifdef S2DEX_TEXT_ENGINE
#include "src/s2d_engine/s2d_config.h"
#include FONT_C_FILE
#endif

#include "DebugPlatform/collision.inc.c"
#include "DebugPlatform/model.inc.c"
#include "test_npc/model.inc.c"
#include "test_npc/anims/data.inc.c"
#include "test_npc/anims/table.inc.c"
#include "Sphere/collision.inc.c"
#include "Sphere/model.inc.c"
#include "left_hand_open_armature/collision.inc.c"
#include "left_hand_cap_armature/collision.inc.c"
#include "left_hand_wing_cap_armature/collision.inc.c"
#include "right_hand_open_armature/collision.inc.c"
#include "armature_002_switch_option_002/collision.inc.c"
#include "left_hand_peace_armature/collision.inc.c"
#include "mario/collision.inc.c"
#include "malon_npc/anims/data.inc.c"
#include "malon_npc/anims/table.inc.c"

#include "debug_sphere/model.inc.c"
#include "ring5/model.inc.c"
#include "lej/collision.inc.c"
#include "lej/model.inc.c"
#include "skyboxDay/model.inc.c"