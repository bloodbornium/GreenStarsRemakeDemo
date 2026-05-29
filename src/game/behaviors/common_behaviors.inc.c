#include "src/game/object_helpers.h"
void bhv_generic_spinning_loop(void) {
    switch (o->oBehParams2ndByte) {
        case 0:
            o->oFaceAngleRoll += 0x80;
            break;
        case 1:
            o->oPosY = o->oHomeY + sins((o->oTimer + o->oCustom1) * 0x200) * 200.0f;
    }
}
void bhv_generic_spinning_init(void) {
    switch (o->oBehParams2ndByte) {
        case 1:
            o->oCustom1 = random_u16() % 255;
            break;
    }
}
void bhv_ring_init(void) {
    cur_obj_set_model(MODEL_RING);
    cur_obj_hide();
}
void bhv_ring_loop(void) {
    struct Object *parent = cur_obj_nearest_object_with_behavior(bhvRingSwitch);
    if (parent == NULL) {
        return;
    }
    if (parent->oCustom1 == 1 && parent->oTimer == 0) {
        cur_obj_unhide();
        o->oAction = 0;
    } else if (parent->oCustom1 == 0) {
        cur_obj_hide();
        return;
    }
    if (parent->oCustom2 >= 5) {
        obj_mark_for_deletion(o);
    }

    if (obj_check_if_collided_with_object(o,gMarioObject) && !o->oAction) {
        parent->oCustom2++;
        cur_obj_play_sound_1(SOUND_OBJ_MRI_SHOOT);
        o->oAction = 1;
    }
    if (o->oAction) {
        o->oFaceAngleYaw += 0x1000;
    } else {
        o->oFaceAngleYaw = o->oAngleToMario;
    }
}
void bhv_challenge_buddy_loop(void) {
    switch (o->oBehParams2ndByte) {
        case 0:
            bhv_challenge_buddy_c1();
            break;
    }
}
void bhv_challenge_buddy_c1(void) {
    if (o->oInteractStatus == INT_STATUS_INTERACTED) {
        o->oCustom1 = 1;
        o->oCustom2 = 1;
        if (set_mario_npc_dialog(MARIO_DIALOG_LOOK_FRONT) == MARIO_DIALOG_STATUS_SPEAK) {
            o->activeFlags |= ACTIVE_FLAG_INITIATED_TIME_STOP;

            obj_turn_toward_object(o,gMarioObject,O_MOVE_ANGLE_YAW_INDEX, 0x800);
            if (cutscene_object_with_dialog(CUTSCENE_DIALOG, o, 6) != 0) {
                o->activeFlags &= ~ACTIVE_FLAG_INITIATED_TIME_STOP;
                set_mario_npc_dialog(MARIO_DIALOG_STOP);

                o->activeFlags &= ~ACTIVE_FLAG_INITIATED_TIME_STOP;

                o->oInteractStatus = INT_STATUS_NONE;

            }
        }
    }
    if (o->oCustom1 == 1) {
        if (gMarioState->action & ACT_FLAG_SWIMMING) {
            o->oCustom2 = 0;
        } else if (gMarioState->pos[1] > 700.0f) {

            o->oCustom2 = 0;
        }
        if (!o->oCustom2) {
            print_text(10,10,"Press L to retry");
        } else {
            struct Object *point = cur_obj_nearest_object_with_behavior(bhvChallengeLocation);

            if (point->oDistanceToMario < 800.0f) {
                o->oCustom1 = 2;

                spawn_star_with_id(point->oPosX,point->oPosY,point->oPosZ,4);
            }
        }
        if (o->oCustom2 == 0 && gPlayer1Controller->buttonPressed & L_TRIG) {
            o->oCustom2 = 1;
            gMarioState->pos[0] = 3135.0f;
            gMarioState->pos[1] = 0;
            gMarioState->pos[2] = 4534.0f;
        }
    }

}
void bhv_bouncy_mushroom_init(void) {
    if ((o->oBehParams >> 24) != 0) {
        cur_obj_scale((float) (o->oBehParams >> 24) / 10.0f);
    }
}
void bhv_bouncy_mushroom(void) {
    switch (o->oAction) {
        case 0: //Waiting till mario comes on the mushroom
            if (gMarioObject->platform == o) {
               o->oAction = 1;
            }
            break;
        case 1: //Depending on timer it either bounces mario or not

            if (o->oTimer < 4) {
                o->header.gfx.scale[1] = 1.0f - ((float) o->oTimer / 7);
            } else if (o->oTimer < 8) {
                o->header.gfx.scale[1] = 1.0f - ((8 - (float) o->oTimer) / 7);
                if (o->oTimer == 4) {
                    //Calculate velocity and direction etc.
                    if (o->oFaceAngleYaw != 0) {
                        gMarioState->faceAngle[1] = o->oFaceAngleYaw;
                    } else {
                        gMarioState->faceAngle[1] = gMarioState->intendedYaw;
                    }
                    cur_obj_play_sound_1(SOUND_ACTION_BOUNCE_OFF_OBJECT);
                    gMarioState->forwardVel = o->oBehParams2ndByte * sins(o->oFaceAnglePitch);
                    gMarioState->vel[1] = (float) o->oBehParams2ndByte * coss(o->oFaceAnglePitch);

                    gMarioState->action = ACT_TRIPLE_JUMP;
                }
            } else {
                o->header.gfx.scale[1] = 1.0f;
                o->oAction = 0;
            }
            break;
    }

}
void bhv_generic_platform(void) {


    switch (o->oBehParams >> 24) {
        case 0:
            o->oPosY = o->oHomeY + sins(o->oTimer * (0x200 - GET_BPARAM3(o->oBehParams) * 3) ) * 0x10 * o->oBehParams2ndByte;
            break;
        case 1:
            o->oForwardVel = sins(o->oTimer * 0x200) * o->oBehParams2ndByte;
            break;
        case 2:
            cur_obj_scale(0.6f);
            if (o->oTimer >= 80) {
                if (o->oTimer >= 96) {
                    o->oTimer = 0;
                    return;
                }
                o->oFaceAnglePitch += 0x0800;

            }
            break;
        case 3:
            if (!o->oAction) {
                    if (gMarioObject->platform == o && o->oSubAction < 48) {
                        o->oSubAction++;
                }
                if (o->oSubAction >= 48) {
                    if (o->oSubAction >= 64) {
                        o->oAction = 1;
                    }
                    o->oSubAction++;
                    o->oFaceAnglePitch += 0x0400;
                }

            } else if (o->oTimer > 80) {
                o->oFaceAnglePitch -= 0x400;
                if (o->oTimer > 96) {
                    o->oAction = 0;
                }
            }

            break;
    }
}
void bhv_lej_loop(void) {
    if (gMarioState->action == ACT_STAR_DANCE_EXIT) {
        return;
    }
    if (o->oBehParams2ndByte) {
        obj_scale_xyz(o,1.0f,(sins(o->oTimer * 200) + 1.0f) * (o->oBehParams >> 24) / 10.0f,1.0f);
    } else {
        obj_scale_xyz(o,1.0f,(sins(o->oTimer * -200) + 1.0f)  * (o->oBehParams >> 24) / 10.0f,1.0f);
    }

}
void bhv_generic_talking_init(void) {
    cur_obj_scale((float) (o->oBehParams >> 24) / 10);
    o->oInteractionSubtype = INT_SUBTYPE_NPC;
}
void bhv_generic_talking_loop(void) {
    if (o->oInteractStatus == INT_STATUS_INTERACTED) {

            if (set_mario_npc_dialog(MARIO_DIALOG_LOOK_FRONT) == MARIO_DIALOG_STATUS_SPEAK) {
                o->activeFlags |= ACTIVE_FLAG_INITIATED_TIME_STOP;

                obj_turn_toward_object(o,gMarioObject,O_MOVE_ANGLE_YAW_INDEX, 0x800);
                if (cutscene_object_with_dialog(CUTSCENE_DIALOG, o, o->oBehParams2ndByte) != 0) {
                    o->activeFlags &= ~ACTIVE_FLAG_INITIATED_TIME_STOP;
                    set_mario_npc_dialog(MARIO_DIALOG_STOP);

                    o->activeFlags &= ~ACTIVE_FLAG_INITIATED_TIME_STOP;

                    o->oInteractStatus = INT_STATUS_NONE;

                }
            }
        }
}

void bhv_retry(void) {
    switch (o->oBehParams2ndByte) {
        case 0:
            jrb_retry_loop();
            break;
    }
}
void jrb_retry_loop(void) {
    struct Object *button = cur_obj_nearest_object_with_behavior(bhvFloorSwitchHiddenObjects);

    switch (o->oAction) {
        case 0:
            if (button->oAction == 2) {
                o->oAction = 1;
            }
            break;
        case 1: // monitoring if retry can be set
            if (button->oAction == 0 && gMarioState->pos[1] < 4350.0f && gMarioState->pos[1] > 0.0f) {
                print_text(10,10,"Press L to retry");
                if (gPlayer1Controller->buttonPressed & L_TRIG) {
                    o->oAction = 0;
                    gMarioState->pos[0] = -1318.0f;
                    gMarioState->pos[1] = 4346.0f;
                    gMarioState->pos[2] = 1044.0f;
                }
            }
            break;
    }


}
#define SCROLLSIZE 15
#define WAVEHEIGHTMAX 300
int phase = 0;
extern Vtx totwc_dl_FlagaWingCap_mesh_layer_1_vtx_1[32];
extern Gfx mat_bitdw_dl_toxic[];
void bhv_anim_coordinator(void) {
    Vtx *a = NULL;
    Gfx *b = NULL;
    phase += 0x20;
    switch (o->oBehParams2ndByte) {
        case 0:
            a = segmented_to_virtual(totwc_dl_FlagaWingCap_mesh_layer_1_vtx_1);
            
            for (int i = 0; i < sizeof(totwc_dl_FlagaWingCap_mesh_layer_1_vtx_1) / 0x10 ; i++) {
                if (i == 0 || i == 1 || i == 22 || i == 23 || i == 25 || i == 27) {
                continue;
            }
                a[i].n.ob[0] = 0
                               + sins(a[i].n.ob[2] * SCROLLSIZE + phase * 17) * WAVEHEIGHTMAX
                               + sins((a[i].n.ob[0] + a[i].n.ob[2] / 4) * SCROLLSIZE + phase * 16)
                                     * WAVEHEIGHTMAX;
            }
            break;
        case 1:
            b = segmented_to_virtual(mat_bitdw_dl_toxic);
            int color = (int) (sins(o->oTimer * 1000) * 20 + 20);
            gDPSetEnvColor(b + 7, color,color,color,255);
            break;
    }
    
}
void bhv_switcher_init(void) {
    spawn_object(o,MODEL_SWITCHER_BASE,bhvStaticObject);
    o->oCustom1 = 1;
}
void bhv_switcher(void) {
    if (gCurrAreaIndex == 1 && gCurrCourseNum == 16) {
        return;
    }
    if (gMarioState->action & (ACT_JUMP | ACT_DOUBLE_JUMP | ACT_TRIPLE_JUMP) && gMarioState->input & INPUT_A_PRESSED && !o->oAction) {
        o->oAction = 1;
        o->oCustom1 = -o->oCustom1;
    }
    if (o->oAction) {
        
        o->oFaceAngleRoll += 0x0800 * o->oCustom1;
        
        if (o->oFaceAngleRoll == 0  || o->oFaceAngleRoll <= -32768) {
            o->oAction = 0;
        }
    }
}
#include "levels/bitdw/bowser1platform/collision_header.h"
void bhv_falling_platform_init(void) {
    switch (gCurrCourseNum) {
        case 16:
            obj_set_collision_data(o,bowser1platform_collision);

            break;
    }
}
void bhv_falling_platform(void) {
    if (gMarioObject->platform == o) {
        o->oAction = 1;
    }

    if (o->oAction) {
        o->oVelY += 0.1f;
        if (o->oPosY < o->oHomeY - 8000.0f) {
            o->oPosY = o->oHomeY;
            o->oVelY = 0.0f;
            o->oAction = 0;
        }      
    }
    o->oPosY -= o->oVelY;
    
}
void bhv_timed_platform(void) {
    struct Object *switchObj;
    
    switch (o->oAction) {
        case BREAKABLE_BOX_ACT_HIDDEN:
            cur_obj_disable_rendering();
            cur_obj_become_intangible();
            if (o->oTimer == 0) {
                breakable_box_init();
            }
            if (o->oHiddenObjectSwitchObj == NULL) {
                o->oHiddenObjectSwitchObj = cur_obj_nearest_object_with_behavior(bhvFloorSwitchHiddenObjects);
                
            }
            switchObj = o->oHiddenObjectSwitchObj;
            if ((switchObj != NULL) && (switchObj->oAction == PURPLE_SWITCH_ACT_TICKING)) {
                o->oAction = BREAKABLE_BOX_ACT_ACTIVE;
                cur_obj_enable_rendering();
                cur_obj_unhide();
            }
            break;
        case BREAKABLE_BOX_ACT_ACTIVE:
            cur_obj_become_tangible();
            o->oTimer = o->oHiddenObjectSwitchObj->oTimer;  
            if (o->oTimer > (400 + (o->oHiddenObjectSwitchObj->oBehParams >> 24) * 10)) {
                o->oAction = 0;
            }      
            if (cur_obj_wait_then_blink(360 + (o->oHiddenObjectSwitchObj->oBehParams >> 24) * 10, 20)) o->oAction = BREAKABLE_BOX_ACT_HIDDEN;
            if (cur_obj_was_attacked_or_ground_pounded()) {
                spawn_mist_particles();
                spawn_triangle_break_particles(30, MODEL_DIRT_ANIMATION, 3.0f, TINY_DIRT_PARTICLE_ANIM_STATE_YELLOW);
                o->oAction = BREAKABLE_BOX_ACT_BROKEN;
                cur_obj_play_sound_2(SOUND_GENERAL_BREAK_BOX);
            }
            load_object_collision_model();
            break;
        case BREAKABLE_BOX_ACT_BROKEN:
            cur_obj_become_intangible();
            cur_obj_disable_rendering();
            o->oInteractStatus = INT_STATUS_NONE;
            switchObj = o->oHiddenObjectSwitchObj;
            if ((switchObj != NULL) && (switchObj->oAction == PURPLE_SWITCH_ACT_IDLE)) {
                o->oAction = BREAKABLE_BOX_ACT_HIDDEN;
            }
         
    }
    if (o->oBehParams2ndByte && dist_between_objects(gMarioObject,o) < 5000.0f) {
        
        if (gMarioState->pos[1] < 5500.0f) {
            o->oHiddenObjectSwitchObj->oTimer = 600;
            level_trigger_warp(gMarioState,0x99);
        }
        
    }
    
}
#include "levels/bitdw/bowser1_dissapear/collision_header.h"
int disAction = 0;
int disSubAction = 0;
void bhv_dissappear_init(void) {
    
    switch (gCurrCourseNum) {
        case 16:
            obj_set_collision_data(o,bowser1_dissapear_collision);
            break;
    }
    
    
}
void bhv_dissappear(void) {
    
    int realAction = disAction ^ o->oBehParams2ndByte;
    switch (realAction) {
        case 0:
            o->oPosX = o->oHomeX;
            o->oPosZ = o->oHomeZ;
            if (disSubAction >= 32) {
                o->oPosX = o->oHomeX + sins(o->oFaceAngleYaw) * 50.0f * (disSubAction - 32);
                o->oPosZ = o->oHomeZ + coss(o->oFaceAngleYaw) * 50.0f * (disSubAction - 32);
                
            }
            break;
        case 1:
            
            o->oPosX = o->oHomeX + sins(o->oFaceAngleYaw) * 50.0f * 32;
            o->oPosZ = o->oHomeZ + coss(o->oFaceAngleYaw) * 50.0f * 32;
            if (disSubAction >= 32) {
                o->oPosX = o->oHomeX + sins(o->oFaceAngleYaw) * 50.0f * (64 - disSubAction);
                o->oPosZ = o->oHomeZ + coss(o->oFaceAngleYaw) * 50.0f * (64 - disSubAction);
                
                
            }
            break;
    }
    
    
    
    load_object_collision_model();
    if (o->oBehParams2ndByte) {
        
        disSubAction++;
    }
    if (disSubAction >= 64 && o->oBehParams2ndByte) {
        disAction ^= 1;
        disSubAction = 0;
    } 
    
    
}
void bhv_flying_planet(void) {
    if (o->oTimer == 1) {
        cur_obj_set_model(0xC1);
        o->oVelY = (float) 500 + random_u16() % 1000;
        o->oCustom1 = 50000 / (int) o->oVelY;
    }
    o->oPosZ += o->oVelY;
    
    if (o->oTimer > o->oCustom1) {
        obj_mark_for_deletion(o);
    }
}