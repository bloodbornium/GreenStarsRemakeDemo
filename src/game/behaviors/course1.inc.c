void bhv_c1_bars_loop(void) {
    switch (o->oAction) {
        case 0:
            break;
        case 1:
            o->oSubAction++;
            if (o->oSubAction == 1) {
                cur_obj_play_sound_2(SOUND_GENERAL_OPEN_IRON_DOOR);   
            }
            else if (o->oSubAction < 30) {
                o->oPosY += 30.0f;
            }
            break;
    }
}