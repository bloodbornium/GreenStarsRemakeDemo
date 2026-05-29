#include "src/game/object_helpers.h"
#include "src/game/level_update.h"
#include "src/game/game_init.h"
#include "src/engine/math_util.h"
void bhv_air_spawner(void) {
    if (o->oTimer > 60 & gMarioCurrentRoom == o->oRoom) {
        
        struct Object *bubble = spawn_object(o,MODEL_BUBBLE,bhvWaterAirBubble);
        bubble->oBehParams = 0x01000000;
        o->oTimer = 0;
    }
    
}
void bhv_jump_bubble(void) {
    switch (o->oAction) {
        case 0:
            o->oPosY = o->oHomeY + 100.0f * sins(o->oTimer * 400);
            
            if (obj_check_if_collided_with_object(gMarioObject,o)) {
                gMarioState->action = ACT_FORWARD_JUMP;
                gMarioState->vel[1] = 40.0f;
                cur_obj_play_sound_1(SOUND_GENERAL_BUBBLES);
                gMarioState->faceAngle[1] = gMarioState->intendedYaw;
                o->oAction++;
                cur_obj_hide();
            }
            break;
        case 1:
            
            if (o->oTimer > 60) {
                o->oAction = 0;
                cur_obj_unhide();
            }
            break;
    }

}

s16 race_counter;
void bhv_racing_ring_init(void) {
    race_counter = 0;
    cur_obj_unhide();
    cur_obj_scale(1.3f);
    if (o->oBehParams2ndByte == 1) {
        cur_obj_set_model(MODEL_RING_BLUE);
        cur_obj_hide();
    } else {
        cur_obj_hide();
        cur_obj_set_model(MODEL_RING_YELLOW);
    }
    if (o->oBehParams2ndByte > 1) {
        cur_obj_hide();
        o->oAction = 2;
    }
    else {
            o->oAction = 2;
    }
}
void bhv_racing_ring(void) {
    struct Object *parent = cur_obj_nearest_object_with_behavior(bhvKoopaSwimmer);
    if (parent->oCustom1 == 1) {
        bhv_racing_ring_init();
    }
    
    switch (o->oAction) {
        case 0:
            if (o->oBehParams2ndByte <= 1) {
                if (parent->oCustom1 != 2) {
                    cur_obj_hide();
                } else if (race_counter <= 1) {
                    cur_obj_unhide();
                }
            }
            if (obj_check_if_collided_with_object(gMarioObject,o) && race_counter == o->oBehParams2ndByte) {
                if (o->oBehParams2ndByte > 1 || parent->oCustom1 == 2) {
                    o->oAction++;
                    race_counter++;
                    if (race_counter == 11) {
                        play_race_fanfare();
                    } else {
                        play_sound(SOUND_MENU_STAR_SOUND, o->header.gfx.cameraToObject);
                    }
                    
                }
                
                
            }
            break;
        case 1:
            if (o->oTimer <= 15) {
                cur_obj_scale(1 - ( (float) o->oTimer / 15.0f));
            }
            
            else {
                cur_obj_hide();
            }
            break;
        case 2:
            if (race_counter == o->oBehParams2ndByte - 1 && parent->oCustom1 == 2) {
                
                cur_obj_unhide();
                cur_obj_set_model(MODEL_RING_BLUE);
                
            } else if (race_counter == o->oBehParams2ndByte) {
                if (race_counter == 10) {
                    cur_obj_set_model(MODEL_RING_RED);
                } else {
                    cur_obj_set_model(MODEL_RING_YELLOW);
                }
                
                o->oAction = 0;
            }
            
            
            break;
    }
    
}
#include "src/game/ingame_menu.h"
#define KOOPA_SPEED 20.0f
void bhv_koopa_swim(void) {
    switch (o->oAction) {
        case 0: // Regular Dialog
            if (o->oDistanceToMario < 500.0f && !o->oSubAction) {
                obj_turn_toward_object(o,gMarioObject,O_MOVE_ANGLE_YAW_INDEX, 0x800);
                create_dialog_box_with_response(8);
                set_mario_npc_dialog(MARIO_DIALOG_LOOK_FRONT);
                o->activeFlags |= ACTIVE_FLAG_INITIATED_TIME_STOP;
                enable_time_stop_including_mario();
                cutscene_object_with_dialog(CUTSCENE_DIALOG, o, 8);
                o->oSubAction++;
            } else if (o->oSubAction == 1 && gDialogResponse != DIALOG_RESPONSE_NONE) {
                
                o->activeFlags &= ~ACTIVE_FLAG_INITIATED_TIME_STOP;
                set_mario_npc_dialog(MARIO_DIALOG_STOP);
                disable_time_stop_including_mario();
                o->activeFlags &= ~ACTIVE_FLAG_INITIATED_TIME_STOP;
                o->oInteractStatus = INT_STATUS_NONE;
                if (gDialogResponse == DIALOG_RESPONSE_NO) {
                    o->oAction++;
                } else {
                    cur_obj_play_sound_2(SOUND_GENERAL_RACE_GUN_SHOT);
                    o->oAction = 2;
                    o->oCustom1 = 2;
                    cur_obj_init_animation(1);
                    play_race_fanfare();
                }
            }
            break;
        case 1: // Waiting until mario gets far away to start again the dialog
            if (o->oDistanceToMario > 1000.0f) {
                o->oAction = 0;
            }
            break;
        case 2: // Actually racing
            Vec3f point;
            Vec3f prevPoint;
            
            if (o->oSubAction == 0) {
                 struct Object *pointObject = obj_find_nearest_object_with_behavior_id(o,bhvRacingRing,o->oSubAction);
                 
                 point[0] = pointObject->oPosX;
                 point[1] = pointObject->oPosY;
                 point[2] = pointObject->oPosZ;
                 prevPoint[0] = o->oHomeX;
                 prevPoint[1] = o->oHomeY;
                 prevPoint[2] = o->oHomeZ;
                if (dist_between_objects(o,pointObject) > 300.0f) obj_turn_toward_object(o,pointObject,O_MOVE_ANGLE_YAW_INDEX,400);

            } else if (o->oSubAction != 11) {
                
                struct Object *pointObject = obj_find_nearest_object_with_behavior_id(o,bhvRacingRing,o->oSubAction);
                struct Object *prevPointObject = obj_find_nearest_object_with_behavior_id(o,bhvRacingRing,o->oSubAction - 1);
                if (dist_between_objects(o,pointObject) > 300.0f) obj_turn_toward_object(o,pointObject,O_MOVE_ANGLE_YAW_INDEX,400);
                point[0] = pointObject->oPosX;
                point[1] = pointObject->oPosY;
                point[2] = pointObject->oPosZ;
                prevPoint[0] = prevPointObject->oPosX;
                prevPoint[1] = prevPointObject->oPosY;
                prevPoint[2] = prevPointObject->oPosZ;
            } else {
                if (race_counter == 11) {
                    o->oAction = 4;
                } else {
                    o->oAction = 3;
                }
                return;
            }
                float x_diff = point[0] - prevPoint[0];
                float y_diff = point[1] - prevPoint[1];
                float z_diff = point[2] - prevPoint[2];
                float length = sqrtf(x_diff * x_diff + y_diff * y_diff + z_diff * z_diff);
                
                o->oFaceAngleYaw = o->oMoveAngleYaw - 0x4000;
                x_diff /= length;
                y_diff /= length;
                z_diff /= length;
                o->oPosX += x_diff * KOOPA_SPEED;
                o->oPosY += y_diff * KOOPA_SPEED;
                o->oPosZ += z_diff * KOOPA_SPEED;
                
                
                
                if ( // check if close
                    absf(o->oPosX - point[0]) < 50.0f && absf(o->oPosY - point[1]) < 50.0f && absf(o->oPosZ - point[2]) < 50.0f)
                {
                    o->oSubAction++;
                    
                }
            break;
        case 3: //retry
            print_text(10,10,"press L to reset");
                if (gPlayer1Controller->buttonPressed & L_TRIG) {
                    o->oAction = 0;
                    o->oFaceAngleYaw = 0;
                    o->oMoveAngleYaw = 0x4000;
                    o->oCustom1 = 1;
                    
                    cur_obj_init_animation(0);
                    level_trigger_warp(gMarioState,0x99);
                    cur_obj_set_pos_to_home();
                }
            break;
        case 4:
            if (o->oDistanceToMario < 500.0f && !o->oSubAction) {
                obj_turn_toward_object(o,gMarioObject,O_MOVE_ANGLE_YAW_INDEX, 0x800);
                
                set_mario_npc_dialog(MARIO_DIALOG_LOOK_FRONT);
                o->activeFlags |= ACTIVE_FLAG_INITIATED_TIME_STOP;
                enable_time_stop_including_mario();
                cutscene_object_with_dialog(CUTSCENE_DIALOG, o, 9);
                o->oSubAction++;
            } else if (o->oSubAction == 1 && gDialogResponse != DIALOG_RESPONSE_NONE) {
                
                o->activeFlags &= ~ACTIVE_FLAG_INITIATED_TIME_STOP;
                set_mario_npc_dialog(MARIO_DIALOG_STOP);
                disable_time_stop_including_mario();
                o->activeFlags &= ~ACTIVE_FLAG_INITIATED_TIME_STOP;
                o->oInteractStatus = INT_STATUS_NONE;
                spawn_star_with_id(o->oPosX,o->oPosY + 500.0f, o->oPosZ,4);
                o->oAction++;
            }
                break;

    }
    
    
}
