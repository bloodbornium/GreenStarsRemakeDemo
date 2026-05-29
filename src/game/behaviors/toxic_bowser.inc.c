void bhv_toxic_bowser_init(void) {

}
void bhv_toxic_bowser(void) {
    o->oFaceAngleYaw = o->oAngleToMario;
    if (obj_check_if_collided_with_object(gMarioObject,o)) {
        print_text_fmt_int(10,10,"%d",(int) o->oDistanceToMario);
    }
    
}