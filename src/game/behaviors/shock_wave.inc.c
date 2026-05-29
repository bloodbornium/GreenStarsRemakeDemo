// shock_wave.inc.c

/**
 * Shockwave scale distance hit points
 */
f32 sBowserShockwaveHitPoints[] = { 1.9f, 2.4f, 4.0f, 4.8f };

/**
 * Bowser's shockwave attack main loop
 */
extern Vtx whomp_shockwave_WhompShockWave_mesh_layer_6_vtx_0[4];
void bhv_bowser_shock_wave_loop(void) {
    s16 fadeFrames = 70;

    // Scale shockwave as the timer goes on
    

    // Slightly reduce opacity each 3 frames
    if (gGlobalTimer % 3 != 0) {
        o->oOpacity--;
    }
    // Reduce opacity faster after 70 frames have passed
    if (o->oTimer > fadeFrames) {
        o->oOpacity -= 5;
    }
    // Delete object when it's fully transparent
    if (o->oOpacity <= 0) {
        obj_mark_for_deletion(o);
    }
    if (gCurrCourseNum == 2) {
        Vtx *tex = segmented_to_virtual(whomp_shockwave_WhompShockWave_mesh_layer_6_vtx_0);
        for (int i = 0; i < 4; i++) {
            tex[i].v.cn[3] = 255 - o->oTimer * 4;
        } 
        if (o->oTimer >= 64) {
            obj_mark_for_deletion(o);
        }
        o->oBowserShockWaveScale = o->oTimer * 30;
    } else {
        o->oBowserShockWaveScale = o->oTimer * 10;
    }
    
    cur_obj_scale(o->oBowserShockWaveScale);
    // If object times is less than 70 frame and Mario is not in the air...
    if (o->oTimer < fadeFrames && !mario_is_in_air_action()) {
        // ..define distance values depending of the scale multiplied by hit points
        f32 distMin1 = o->oBowserShockWaveScale * sBowserShockwaveHitPoints[0];
        f32 distMax1 = o->oBowserShockWaveScale * sBowserShockwaveHitPoints[1];
        f32 distMin2 = o->oBowserShockWaveScale * sBowserShockwaveHitPoints[2];
        f32 distMax2 = o->oBowserShockWaveScale * sBowserShockwaveHitPoints[3];
        // If Mario is in between distMin and distMax values, shock him
        if ((distMin1 < o->oDistanceToMario && o->oDistanceToMario < distMax1)
            || (distMin2 < o->oDistanceToMario && o->oDistanceToMario < distMax2)) {
            gMarioObject->oInteractStatus |= INT_STATUS_MARIO_SHOCKWAVE;
        }
    }
}
