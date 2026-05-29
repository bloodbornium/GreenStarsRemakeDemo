void bhv_checkerboard_spawner(void) {
    o->oFaceAnglePitch -= 0x0100;
    
}
void bhv_checkerboard_spawner_init(void) {
    struct Object *pointer = NULL;
    
    pointer = spawn_object_relative(0,1000,0,0,o,MODEL_CHECKER_PLATFORM,bhvCheckerPlatform);
    pointer->oCustom1 = 0x4000;
    pointer = spawn_object_relative(0,0,1000,0,o,MODEL_CHECKER_PLATFORM,bhvCheckerPlatform);
    pointer->oCustom1 = 0x8000;
    pointer = spawn_object_relative(0,-1000,0,0,o,MODEL_CHECKER_PLATFORM,bhvCheckerPlatform);
    pointer->oCustom1 = 0xA000;
    pointer = spawn_object_relative(0,0,-1000,0,o,MODEL_CHECKER_PLATFORM,bhvCheckerPlatform);
    pointer->oCustom1 = 0x0000;
}
void bhv_checker_platform(void) {
    struct Object *parent = cur_obj_nearest_object_with_behavior(bhvCheckerPlatformBase);
    if (!parent) return;
    

    f32 r = 1000.0f;

    s16 yaw   = parent->oFaceAngleYaw;
    s16 pitch = parent->oFaceAnglePitch + o->oCustom1;

    f32 cosPitch = coss(pitch);

    o->oPosX = parent->oPosX + r * cosPitch * sins(yaw);
    o->oPosZ = parent->oPosZ + r * cosPitch * coss(yaw);
    o->oPosY = parent->oPosY + r * sins(pitch);
}