// warp.inc.c

void bhv_warp_init(void) {
    u8 bparam = GET_BPARAM4(o->oBehParams);
    if (save_file_get_total_star_count(gCurrSaveFileNum - 1, COURSE_MIN - 1, COURSE_MAX - 1) < bparam) {
        
        obj_mark_for_deletion(o);
        return;
    } else if (bparam == 27 && !(save_file_get_flags() & SAVE_FLAG_UNLOCKED_BASEMENT_DOOR)) {
        obj_mark_for_deletion(o);
        return;
    }
    u16 radius = GET_BPARAM1(o->oBehParams);

    if (radius == 0) {
        o->hitboxRadius = 50.0f;
    } else if (radius == 0xFF) {
        o->hitboxRadius = 10000.0f;
    } else {
        o->hitboxRadius = radius * 10.0f;
    }
    o->hitboxHeight = 50.0f;
    if (GET_BPARAM3(o->oBehParams) != 0) {
        o->hitboxHeight = 10.0f * GET_BPARAM3(o->oBehParams);
    } 
    
#ifdef WARP_HITBOXES
    struct Object *debug = spawn_object(o,MODEL_DEBUG_SPHERE,WarpHitboxesDebug);
    debug->header.gfx.scale[0] = o->hitboxRadius / 100;
    debug->header.gfx.scale[1] = o->hitboxHeight / 100;
    debug->header.gfx.scale[2] = o->hitboxRadius / 100;
    
#endif
}

void bhv_warp_loop(void) {
    

    o->oInteractStatus = INT_STATUS_NONE;
}

// identical to the above function except for o->hitboxRadius
void bhv_fading_warp_loop() {
    if (o->oTimer == 0) {
        u16 radius = GET_BPARAM1(o->oBehParams);

        if (radius == 0) {
            o->hitboxRadius = 85.0f;
        } else if (radius == 0xFF) {
            o->hitboxRadius = 10000.0f;
        } else {
            o->hitboxRadius = radius * 10.0f;
        }
        o->hitboxHeight = 50.0f;
    }

    o->oInteractStatus = INT_STATUS_NONE;
}
