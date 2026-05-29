// thwomp.inc.c

void grindel_thwomp_act_on_ground(void) {
    if (o->oTimer == 0) {
        o->oThwompRandomTimer = random_float() * 10.0f + 20.0f;
    }
    if (o->oTimer > o->oThwompRandomTimer) {
        o->oAction = GRINDEL_THWOMP_ACT_RISING;
    }
}

void grindel_thwomp_act_falling(void) {
    o->oVelY += -4.0f;
    o->oPosY += o->oVelY;
    if (o->oPosY < o->oHomeY) {
        o->oPosY = o->oHomeY;
        o->oVelY = 0.0f;
        o->oAction = GRINDEL_THWOMP_ACT_LAND;
    }
}

void grindel_thwomp_act_land(void) {
    if (o->oTimer == 0 && o->oDistanceToMario < 1500.0f) {
        cur_obj_shake_screen(SHAKE_POS_SMALL);
        cur_obj_play_sound_2(SOUND_OBJ_THWOMP);
    }
    if (o->oTimer >= 10) {
        o->oAction = GRINDEL_THWOMP_ACT_ON_GROUND;
    }
}
#include "src/game/object_helpers.h"
void grindel_thwomp_act_floating(void) {
    if (o->oTimer == 0) {
        o->oThwompRandomTimer = random_float() * 30.0f + 10.0f;
    }
    if (o->oTimer > o->oThwompRandomTimer) {
        o->oAction = GRINDEL_THWOMP_ACT_FALLING;
    }
}

void grindel_thwomp_act_rising(void) {
    if (o->oBehParams2ndByte + 40 < o->oTimer) {
        o->oAction = GRINDEL_THWOMP_ACT_FLOATING;
        o->oPosY += 5.0f;
    } else {
        o->oPosY += 10.0f;
    }
}

ObjActionFunc sGrindelThwompActions[] = {
    grindel_thwomp_act_rising,
    grindel_thwomp_act_floating,
    grindel_thwomp_act_falling,
    grindel_thwomp_act_land,
    grindel_thwomp_act_on_ground
};

void bhv_grindel_thwomp_loop(void) {
    cur_obj_call_action_function(sGrindelThwompActions);
}
void bhv_thwomp_wide_init(void) {
    o->oCustom1 = 64;
    o->oCustom2 = random_u16();
    switch (o->oBehParams2ndByte) {
        case 0:
            obj_scale_xyz(o,2.0,2.0,2.0);
            break;
        case 1:
            obj_scale_xyz(o,2.0,2.0,2.0);
            break;
        case 2:
            obj_scale_xyz(o,3.0f,3.0f,3.0f);
            break;
    }
}
#include "src/game/game_init.h"
void bhv_thwomp_wide(void) {
    if (o->oCustom3 >= o->oCustom2) {
        o->oCustom2 = random_u16();
        o->oCustom3 = 0;
        o->oAnimState ^= 1;
    }
    o->oCustom3 += 512;
    switch (o->oBehParams2ndByte) {
        case 0: 
            o->oCustom1++;
            o->oForwardVel = sins(o->oCustom1 * 0x100) * (float) (o->oBehParams >> 24);
            break;
        case 1:
            o->oCustom1++;
            o->oVelY = sins(o->oTimer * 0x100) * 12.0f;
            o->oPosY += o->oVelY;
            break;
        case 2:
            o->oPosY = o->oHomeY +  sins(gGlobalTimer * 0x100) * 800.0f;
            break;
    }

    
}