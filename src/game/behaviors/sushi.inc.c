// sushi.inc.c

void bhv_sushi_shark_loop(void) {
    

    o->oPosX = o->oHomeX + sins(o->oSushiSharkAngleFromHome) * 1700.0f;
    o->oPosZ = o->oHomeZ + coss(o->oSushiSharkAngleFromHome) * 1700.0f;
    o->oPosY = o->oHomeY + sins(o->oSushiSharkAngleFromHome) * 200.0f;

    o->oMoveAngleYaw = o->oSushiSharkAngleFromHome + 0x4000;
    o->oSushiSharkAngleFromHome += 0x80;

    if (gMarioObject->oPosY  > -500.0f) {
        if (o->oPosY  > -200.0f) {
            spawn_object_with_scale(o, MODEL_WAVE_TRAIL, bhvObjectWaveTrail, 4.0f);
        }
    }
    if (!(o->oTimer & 0x0F)) {
        cur_obj_play_sound_2(SOUND_OBJ_SUSHI_SHARK_WATER_SOUND);
    }

    o->oInteractStatus = INT_STATUS_NONE;
}
