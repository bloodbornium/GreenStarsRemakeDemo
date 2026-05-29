void init_npc(void) {
    o->oInteractionSubtype = INT_SUBTYPE_NPC;
    o->oAction = 0;
    o->oSubAction = 0;
}
void bhv_malon_npc_loop(void) {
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
#include "levels/castle_grounds/Ov1_DoorClosed/collision_header.h"
#include "levels/castle_grounds/Ov1_DoorOpen/collision_header.h"
#include "levels/castle_grounds/Ov1Waterfall1/collision_header.h"
#include "levels/castle_grounds/Ov1Waterfall2/collision_header.h"

void bhv_house_doors1_init(void) {
    if (save_file_get_total_star_count(gCurrSaveFileNum - 1, COURSE_MIN - 1, COURSE_MAX - 1) > 4) {
        cur_obj_set_model(MODEL_OV1_DOORS_OPEN);
        o->collisionData = segmented_to_virtual(Ov1_DoorOpen_collision);
    } else {
        cur_obj_set_model(MODEL_OV1_DOORS_CLOSED);
        o->collisionData = segmented_to_virtual(Ov1_DoorClosed_collision);
    }
}
void bhv_rocket_lid_init(void) {
    if (save_file_get_total_star_count(gCurrSaveFileNum - 1, COURSE_MIN - 1, COURSE_MAX - 1) >= 27 && save_file_get_flags() & SAVE_FLAG_UNLOCKED_BASEMENT_DOOR) {
        obj_mark_for_deletion(o);
    }
}
void bhv_waterfall_init(void) {
    if (save_file_get_total_star_count(gCurrSaveFileNum - 1, COURSE_MIN - 1, COURSE_MAX - 1) > 4) {
        cur_obj_set_model(MODEL_WATERFALL2);
        o->collisionData = segmented_to_virtual(Ov1Waterfall2_collision);
    } else {
        cur_obj_set_model(MODEL_WATERFALL1);
        o->collisionData = segmented_to_virtual(Ov1Waterfall1_collision);
    }
}
void bhv_outoforder_init(void) {
    if (save_file_get_total_star_count(gCurrSaveFileNum - 1, COURSE_MIN - 1, COURSE_MAX - 1) >= 40) {
        obj_mark_for_deletion(o);
    }
}

void bhv_bowser_lid_init(void) {
    if (save_file_get_total_star_count(gCurrSaveFileNum - 1, COURSE_MIN - 1, COURSE_MAX - 1) >= 15) {
        obj_mark_for_deletion(o);
    }
}
void bhv_wingcap_platform_init(void) {
    if(save_file_get_total_star_count(gCurrSaveFileNum - 1,COURSE_MIN - 1, COURSE_MAX - 1) < 10 ) {
        obj_mark_for_deletion(o);
    }
    if (o->oBehParams2ndByte == 1) {
        cur_obj_scale(2.0f);
        
        
    }
}
void bhv_wingcap_platform(void) {
    if (o->oBehParams2ndByte == 2) {
        return;
    }
    o->oFaceAngleYaw += 0x80;
    if (!o->oBehParams2ndByte) {
        if (gMarioObject->platform == o) {
            float diff = o->oPosY - (o->oHomeY - 200);
            if (ABS(diff) < 0.1f) return;
            o->oPosY -= diff / 40;
        } else if (o->oPosY < o->oHomeY) {
            float diff = o->oHomeY - o->oPosY;
            if (ABS(diff) < 0.1f) return;
            o->oPosY += diff / 40;
        }
    } else {
        if (gMarioObject->platform == o) {
            //gCamera->cutscene = 255;
            o->oAction = 1;
            
        }
        if (o->oAction) {
            o->oVelY += 5.0f;
            o->oPosY += o->oVelY;
            gCamera->focus[0] = o->oPosX;
            gCamera->focus[1] = o->oPosY;
            gCamera->focus[2] = o->oPosZ;
            gMarioState->pos[1] = o->oPosY += 100.0f;
        }
    }
    
}