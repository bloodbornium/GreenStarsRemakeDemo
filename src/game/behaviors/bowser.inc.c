// bowser.inc.c
int sActionCountdown;
/**
 * Behavior for Bowser and it's actions (Tail, Flame, Body)
 */

// Bowser's Tail

/**
 * Checks whenever the Bowser and his tail should be intangible or not
 * By default it starts tangible
 */
void bowser_tail_anchor_act_default(void) {
    struct Object *bowser = o->parentObj;
    cur_obj_become_tangible();
    cur_obj_scale(1.0f);

    if (bowser->oAction == BOWSER_ACT_TILT_LAVA_PLATFORM) {
        // Bowser cannot be touched when he tilts BitFS platform
        bowser->oIntangibleTimer = -1;
    } else if (obj_check_if_collided_with_object(o, gMarioObject)) {
        // When Mario collides his tail, it now gets
        // intangible so he can grab it through
        bowser->oIntangibleTimer = 0;
        o->oAction = BOWSER_ACT_TAIL_TOUCHED_MARIO;
    } else {
        bowser->oIntangibleTimer = -1;
    }
}

/**
 * While Bowser get's thrown, wait 30 frames then
 * return to the default tail action check
 */
void bowser_tail_anchor_thrown(void) {
    if (o->oTimer > 30) {
        o->oAction = BOWSER_ACT_TAIL_DEFAULT;
    }
}

/**
 * Makes the tail intangible so Mario can grab it
 */
void bowser_tail_anchor_act_touched_mario(void) {
    // Return to main action when Bowser tilts BitFS platform
    if (o->parentObj->oAction == BOWSER_ACT_TILT_LAVA_PLATFORM) {
        o->parentObj->oIntangibleTimer = -1;
        o->oAction = BOWSER_ACT_TAIL_DEFAULT;
    }
    cur_obj_become_intangible();
}

ObjActionFunc sBowserTailAnchorActions[] = {
    bowser_tail_anchor_act_default,
    bowser_tail_anchor_thrown,
    bowser_tail_anchor_act_touched_mario,
};

/**
 * Bowser's tail main loop
 */



/**
 * Bowser's shockwave attack, spawns only in BitS
 */
s32 bowser_spawn_shockwave(void) {
    if (o->oBehParams2ndByte == BOWSER_BP_BITS) {
        
        struct Object *wave = spawn_object(o, 0xC4, bhvBowserShockWave);
        wave->oPosY = o->oFloorHeight;
        return TRUE;
    }
    return FALSE;
}




void bowser_act_idle(void) {
    obj_turn_toward_object(o,gMarioObject,0x10,800);
    cur_obj_init_animation(BOWSER_ANIM_IDLE);
    if (sActionCountdown > 60) {
        sActionCountdown = 60;
    }
    
}
s16 sTouHouPatterns[4][16][2] = {
    {
        {1,0},{1,0x2000},{1,0x4000},{1,0x6000},
        {3,0},{2,0},{3,0x4000},{3,0xA000},
        {2,0},{3,0x8000},{1,0x6000},{1,0x2000},
        {2,0},{2,0},{3,0},{1,0}
    },
    {
        {3,0x8000},{1,0x4000},{2,0},{1,0x2000},
        {2,0},{3,0},{1,0x6000},{3,0xA000},
        {1,0},{2,0},{3,0x4000},{1,0},
        {2,0},{1,0x8000},{3,0},{1,0x2000}
    },
    {
        {2,0},{1,0x6000},{3,0x4000},{1,0},
        {3,0xA000},{2,0},{1,0x2000},{3,0},
        {1,0x8000},{2,0},{1,0x4000},{3,0x8000},
        {1,0},{2,0},{3,0x2000},{1,0x6000}
    },
    {
        {1,0x2000},{3,0},{2,0},{1,0x8000},
        {3,0x4000},{1,0x6000},{2,0},{3,0xA000},
        {1,0},{2,0},{3,0x8000},{1,0x4000},
        {3,0},{2,0},{1,0},{1,0x6000}
    }
};
void bowser_act_touhou_attack(void) {
    obj_turn_toward_object(o,gMarioObject,0x10,800);
    cur_obj_init_animation(BOWSER_ANIM_EDGE_MOVE);
    if (o->oTimer % 24 == 0) {
        cur_obj_play_sound_2(SOUND_OBJ2_BOWSER_ROAR);
        int beh = sTouHouPatterns[o->oSubAction][o->oTimer >> 4][0] - 1;
        if (beh < 0) {
            return;
        }
        cur_obj_play_sound_1(SOUND_GENERAL_WING_FLAP);
        int param = sTouHouPatterns[o->oSubAction][o->oTimer >> 4][1];
        struct Object *attack = spawn_object(o,0xA0 + beh, bhvTouHouAttack);
        attack->oBehParams2ndByte = beh;
        attack->oFaceAngleYaw = param;
        //position decision
        if (beh == 1) {
            attack->oPosX = o->oHomeX + o->oDistanceToMario * sins(o->oFaceAngleYaw + param);
            attack->oPosZ = o->oHomeZ + o->oDistanceToMario * coss(o->oFaceAngleYaw) + param;
        }
        
    }
}
void destroy_platforms(void) {
    cur_obj_play_sound_1(SOUND_GENERAL_BOWSER_PLATFORM_FALL);
    for (int i = 0; i < 6; i++) {
        struct Object *platform = obj_find_nearest_object_with_behavior_id(o,bhvBowserPlatform,i);
        platform->oCustom2 = 1;
    }
}
void bowser_act_platform_attack(void) {
    obj_turn_toward_object(o,gMarioObject,0x10,800);
    struct Object *ball = NULL;
    if (cur_obj_check_if_at_animation_end()) {
        cur_obj_init_animation(BOWSER_ANIM_IDLE);
    }
    
    if (o->oSubAction) {
        o->oSubAction = 0;
        cur_obj_init_animation_and_extend_if_at_end(BOWSER_ANIM_BREATH_UP);
    }
    switch (o->oHealth) {
        case 3:
            if (o->oTimer < 120) {
                sActionCountdown++;
            }
            
            if (o->oTimer == 0) {
                for (int i = 0; i < 6; i++) {
                    struct Object *platform = spawn_object(o,0xC2,bhvBowserPlatform);
                    cur_obj_init_animation_and_extend_if_at_end(BOWSER_ANIM_DANCE);
                    cur_obj_play_sound_2(SOUND_OBJ2_BOWSER_ROAR);

                    platform->oMoveAngleYaw = i * 10922;
                    platform->oPosY = o->oPosY + 400.0f;
                    platform->oBehParams2ndByte = i;
                }
            } else if (o->oTimer == 90) {
                struct Object *wave = spawn_object(o, 0xC4, bhvToxicDamagePlatform);
                cur_obj_init_animation_and_extend_if_at_end(BOWSER_ANIM_DANCE);
                cur_obj_play_sound_2(SOUND_OBJ2_BOWSER_ROAR);
                wave->oPosY = o->oFloorHeight;
                
            } else if (o->oTimer == 120) {
                cur_obj_init_animation_and_extend_if_at_end(BOWSER_ANIM_BREATH_UP);
                spawn_object(o,0xc0,bhvPowerball);
            }
            ball = cur_obj_nearest_object_with_behavior(bhvPowerball);
            break;
        case 2:
            if (o->oTimer < 120) {
                sActionCountdown++;
            }
            
            if (o->oTimer == 0) {
                for (int i = 0; i < 6; i++) {
                    struct Object *platform = spawn_object(o,0xC2,bhvBowserPlatform);
                    cur_obj_init_animation_and_extend_if_at_end(BOWSER_ANIM_DANCE);
                    cur_obj_play_sound_2(SOUND_OBJ2_BOWSER_ROAR);
                    platform->oMoveAngleYaw = i * 10922;
                    platform->oPosY = o->oPosY + 400.0f;
                    platform->oBehParams2ndByte = i;
                    platform->oCustom1 = 1;
                }
            } else if (o->oTimer == 90) {
                struct Object *wave = spawn_object(o, 0xC4, bhvToxicDamagePlatform);
                cur_obj_init_animation_and_extend_if_at_end(BOWSER_ANIM_DANCE);
                cur_obj_play_sound_2(SOUND_OBJ2_BOWSER_ROAR);
                wave->oPosY = o->oFloorHeight;
                
                for (int i = 0; i < 6; i++) {
                    struct Object *platform = spawn_object(o,0xC2,bhvBowserPlatform);
                    
                    platform->oMoveAngleYaw = i * 10922 + 5461;
                    platform->oPosY = o->oPosY + 800.0f;
                    platform->oBehParams2ndByte = i;
                }
                
            } else if (o->oTimer == 180) {
                spawn_object(o,0xc0,bhvPowerball);
                cur_obj_init_animation_and_extend_if_at_end(BOWSER_ANIM_BREATH_UP);
            }
            ball = cur_obj_nearest_object_with_behavior(bhvPowerball);
            break;
        case 1:
            if (o->oTimer < 180) {
                sActionCountdown++;
            }
            
            if (o->oTimer == 0) {
                for (int i = 0; i < 6; i++) {
                    struct Object *platform = spawn_object(o,0xC2,bhvBowserPlatform);
                    cur_obj_init_animation_and_extend_if_at_end(BOWSER_ANIM_DANCE);
                    cur_obj_play_sound_2(SOUND_OBJ2_BOWSER_ROAR);
                    platform->oMoveAngleYaw = i * 10922;
                    platform->oPosY = o->oPosY + 400.0f;
                    platform->oBehParams2ndByte = i;
                    platform->oCustom1 = 1;
                }
            } else if (o->oTimer == 90) {
                struct Object *wave = spawn_object(o, 0xC4, bhvToxicDamagePlatform);
                cur_obj_init_animation_and_extend_if_at_end(BOWSER_ANIM_DANCE);
                cur_obj_play_sound_2(SOUND_OBJ2_BOWSER_ROAR);
                wave->oPosY = o->oFloorHeight;
                
                for (int i = 0; i < 6; i++) {
                    struct Object *platform = spawn_object(o,0xC2,bhvBowserPlatform);
                    platform->oMoveAngleYaw = i * 10922 + 5461;
                    platform->oPosY = o->oPosY + 800.0f;
                    platform->oBehParams2ndByte = i;
                    platform->oCustom1 = 1;
                }
                
            } else if (o->oTimer == 180) {
                cur_obj_init_animation_and_extend_if_at_end(BOWSER_ANIM_DANCE);
                cur_obj_play_sound_2(SOUND_OBJ2_BOWSER_ROAR);
                for (int i = 0; i < 6; i++) {
                    struct Object *platform = spawn_object(o,0xC2,bhvBowserPlatform);
                    platform->oMoveAngleYaw = i * 10922;
                    platform->oPosY = o->oPosY + 1200.0f;
                    platform->oBehParams2ndByte = i;
                }
                
            } else if (o->oTimer == 270) {
                cur_obj_init_animation_and_extend_if_at_end(BOWSER_ANIM_BREATH_UP);
                spawn_object(o,0xc0,bhvPowerball);
            }
            ball = cur_obj_nearest_object_with_behavior(bhvPowerball);
            break;

    }
    
    
    if (sActionCountdown < 30 && ball != NULL) {
        sActionCountdown++;
    }
}

void bowser_act_damaged(void) {
    
    if (o->oTimer == 0) {
        spawn_object(o, MODEL_EXPLOSION, bhvExplosion);
        cur_obj_play_sound_1(SOUND_GENERAL_EXPLOSION6);
        o->oVelY = 70.0f;
        o->oMoveAngleYaw = o->oBowserAngleToCenter + 0x8000;
        //o->oBowserEyesShut = TRUE; // close eyes
    }
    // Play flip animation
    if (o->oSubAction == 0) {
        if (o->oHealth) {
            cur_obj_init_animation_and_check_if_near_end(BOWSER_ANIM_FALL_DOWN);
        } else {
            cur_obj_init_animation_and_check_if_near_end(BOWSER_ANIM_LAY_DOWN);
        }
        
        o->oSubAction++;
        o->oBowserTimer = 0;
    // Play flip animation again, extend it and play bounce effects
    } else if (o->oSubAction == 1) {
        // cur_obj_init_animation_with_sound(BOWSER_ANIM_FLIP);
        // cur_obj_extend_animation_if_at_end();
        
        // Reset vel and stand up
        if (sActionCountdown < 45) {
            
            
            o->oVelY = 0.0f;
            o->oForwardVel = 0.0f;
            o->oSubAction++;
        }
    // Play these actions once he is stand up
    }
    if (sActionCountdown <= 1 && o->oHealth != 0) {
        if (o->oHealth > 0) {
            o->oAction = 0;
        sActionCountdown = 60;
        }
    }
    if  (sActionCountdown <= 20 && o->oHealth == 0) {
        o->oAction = 4;
            sActionCountdown = 60;
    }

}
void bowser_spawn_collectable(void) {
    if (o->oBehParams2ndByte == BOWSER_BP_BITS) {
        gSecondCameraFocus = spawn_object(o, MODEL_STAR, bhvGrandStar);
    } else {
        gSecondCameraFocus = spawn_object(o, MODEL_BOWSER_KEY, bhvBowserKey);
        cur_obj_play_sound_2(SOUND_GENERAL2_BOWSER_KEY);
    }
    gSecondCameraFocus->oAngleVelYaw = o->oAngleVelYaw;
}
s32 bowser_dead_twirl_up(void) {
    s32 ret = FALSE;

    // Set angle rotation once he has low X scale value
    if (o->header.gfx.scale[0] < 0.8f) {
        o->oAngleVelYaw += 0x80;
    }
    // Slowly scale down his X and Z value
    if (o->header.gfx.scale[0] > 0.2f) {
        o->header.gfx.scale[0] = o->header.gfx.scale[0] - 0.02f;
        o->header.gfx.scale[2] = o->header.gfx.scale[2] - 0.02f;
    } else {
        // Now scale down his Y value (and send Bowser up)
        o->header.gfx.scale[1] = o->header.gfx.scale[1] - 0.01f;
        o->oVelY = 20.0f;
        o->oGravity = 0.0f;
    }
    // At half Y scale value, he is high enough, so we are done
    if (o->header.gfx.scale[1] < 0.5f) {
        ret = TRUE;
    }
    // Copy angle rotation to moving rotation
    o->oMoveAngleYaw += o->oAngleVelYaw;
    // Slowly fade out
    if (o->oOpacity >= 3) {
        o->oOpacity -= 2;
    }

    return ret;
}
s32 bowser_dead_default_stage_ending(void) {
    if (o->oBowserTimer < 2) {
        // Lower music volume
        if (o->oBowserTimer == 0) {
            seq_player_lower_volume(SEQ_PLAYER_LEVEL, 60, 40);
            o->oBowserTimer++;
        }
        // Play Bowser defeated dialog
        if (cur_obj_update_dialog(MARIO_DIALOG_LOOK_UP,
            (DIALOG_FLAG_TEXT_DEFAULT | DIALOG_FLAG_TIME_STOP_ENABLED),
            DIALOG_016, 0)) {
            // Dialog is done, fade out music and play explode sound effect
            o->oBowserTimer++;
            cur_obj_play_sound_2(SOUND_GENERAL2_BOWSER_EXPLODE);
            seq_player_unlower_volume(SEQ_PLAYER_LEVEL, 60);
            seq_player_fade_out(SEQ_PLAYER_LEVEL, 1);
        }
    // Hide Bowser and spawn collectable once done twirling
    } else if (bowser_dead_twirl_up()) {
        cur_obj_scale(0);
        save_file_set_flags(SAVE_FLAG_UNLOCKED_BASEMENT_DOOR);
        o->oForwardVel = 0;
        o->oVelY = 0;
        o->oGravity = 0;
        spawn_triangle_break_particles(20, MODEL_YELLOW_COIN, 1.0f, 0);
        bowser_spawn_collectable();
        set_mario_npc_dialog(MARIO_DIALOG_STOP);
        return TRUE;
    }
    return FALSE;
}
s32 bowser_dead_wait_for_mario(void) {
    s32 ret = FALSE;
    cur_obj_become_intangible();
    if (cur_obj_init_animation_and_check_if_near_end(BOWSER_ANIM_LAY_DOWN) && o->oDistanceToMario < 700.0f
        && abs_angle_diff(gMarioObject->oMoveAngleYaw, o->oAngleToMario) > 0x6000) {
        ret = TRUE;
    }
    cur_obj_extend_animation_if_at_end();
    o->oBowserTimer = 0;
    return ret;
}
#include "src/game/ingame_menu.h"
void bowser_act_dead(void) {
    sActionCountdown = 100;
    switch (o->oSubAction) {
        case BOWSER_SUB_ACT_DEAD_FLY_BACK:
            o->oSubAction = 1;
            break;

        case BOWSER_SUB_ACT_DEAD_BOUNCE:
                o->oBowserEyesShut = TRUE; // close eyes
                
                if (o->oMoveFlags & OBJ_MOVE_LANDED) {
                    cur_obj_play_sound_2(SOUND_OBJ_BOWSER_WALK);
                }
                if (o->oMoveFlags & OBJ_MOVE_ON_GROUND) {
                    o->oForwardVel = 0.0f;
                    o->oSubAction++; // BOWSER_SUB_ACT_DEAD_WAIT
                }
            break;

        case BOWSER_SUB_ACT_DEAD_WAIT:
            // Check if Mario is close to Bowser
            if (bowser_dead_wait_for_mario()) {
                o->oBowserTimer = 0;
                o->activeFlags |= ACTIVE_FLAG_DITHERED_ALPHA;
                o->oSubAction++; // BOWSER_SUB_ACT_DEAD_DEFAULT_END
                
            }
            break;

        case BOWSER_SUB_ACT_DEAD_DEFAULT_END:
            if (bowser_dead_default_stage_ending()) {
                o->oSubAction++; // BOWSER_SUB_ACT_DEAD_DEFAULT_END_OVER
            }
            break;
    }
}
#include "src/game/cutscene.h"
struct CutsceneSplinePoint bowser_1_area_1_spline_CutsceneBowserSpline2[] = {
	{ 0, 50, { 203, 8294, 1566 }},
	{ 1, 40, { 454, 8319, 1008 }},
	{ 2, 20, { 1099, 8319, -286 }},
	{ 3, 20, { 783, 8319, -1868 }},
	{ 4, 15, { 638, 8319, -2994 }},
	{ 5, 10, { 40, 8319, -3229 }},
	{ -1, 10, { -1176, 8319, -3229 }},
};


void bowser_act_cutscene(void) {
    sActionCountdown = 100;
    if (o->oTimer == 0) {
        cur_obj_play_sound_2(SOUND_OBJ2_BOWSER_ROAR);
    }
    cur_obj_init_animation(BOWSER_ANIM_IDLE);
    obj_turn_toward_object(o,gMarioObject,0x10,800);
    initialize_cutscene();
     if (gCutsceneCam->timer == 60) {
        create_dialog_box(DIALOG_015);
    } else if (gCutsceneCam > 60 && gDialogResponse != DIALOG_RESPONSE_NONE) {
        o->oAction = 0;
        sActionCountdown = 10;
        end_cutscene();
        return;
    }
    gCutsceneCam->timer++;
    focus_cam_on_actor(o);
    
    freeze_mario();
    move_point_along_spline(gCutsceneCam->pos,bowser_1_area_1_spline_CutsceneBowserSpline2,&sCutsceneProgressSpline,&sCutsceneSplineProgress);


}

ObjActionFunc sBowserActions[] = {
    bowser_act_idle,
    bowser_act_touhou_attack,
    bowser_act_platform_attack,
    bowser_act_damaged,
    bowser_act_dead,
    bowser_act_cutscene
};
/**
 * Bowser's main loop
 * Actions:
 * 0: bowser_idle, waiting random time
 *  1: bowser does kamek volcano type attack
 *  2: bowser does main damaging attack
 *  3: bowser is damaged
 *  4: bowser is dead
 */
u8 firstAttack = 0;
int lastAttack = 0;

void bhv_bowser_loop(void) {
    
    gHudDisplay.flags |= HUD_DISPLAY_FLAG_BOWSER;
    int targetHealth = o->oHealth * 32;
    if (targetHealth < gHudDisplay.bossHealth) {
        gHudDisplay.bossHealth--;
    } else if (targetHealth > gHudDisplay.bossHealth) {
        gHudDisplay.bossHealth++;
    }
    
    int attack;
    sActionCountdown--;
    if (sActionCountdown == 0) { // random action
        int random_choice;
        if (firstAttack) {
            
            int invalidAttack = 1;
            while (invalidAttack) {
                int random_attack = random_u16() % 20;
                if (random_attack < 4) {
                    if (o->oAction == 0) {
                        lastAttack++;
                        
                    }
                    if (lastAttack < 1 || o->oAction != 0) {                                                        
                            attack = 0;
                    }
                    
                    
                } else if (random_attack < 12) {    
                    
                    if (o->oAction == 1) {
                        lastAttack++;
                        
                    }
                    if (lastAttack < 2 || o->oAction != 1) {
                            
                            invalidAttack = 0;
                            attack = 1;
                    }
                    if (lastAttack >= 2 && o->oAction != 1) {
                                lastAttack = 0;
                    }
                } else {
                    if (o->oAction == 2) {
                        lastAttack++;
                        
                    }
                    if (lastAttack < 2 || o->oAction != 2) {
                            
                            invalidAttack = 0;
                            attack = 2;
                    }
                    if (lastAttack >= 2 && o->oAction != 2) {
                                lastAttack = 0;
                    }
                }
            }
        } else {
            firstAttack = 1;
            attack = 1;
        }
        set_bowser_attack(attack);
        

    }
    o->oInteractStatus = 0;
    
    cur_obj_align_gfx_with_floor();
    cur_obj_update_floor_and_walls();
    cur_obj_call_action_function(sBowserActions);
    cur_obj_move_standard(-78);
}
void set_bowser_attack(int attack) {
    switch(attack) {
        case 0:
            o->oAction = 0;
            sActionCountdown = 60;
            break;
        case 1:
            o->oAction = 1;
            sActionCountdown = ((4 - o->oHealth ) << 6);
            break;
        case 2:
            o->oAction = 2;
            sActionCountdown = ((4 - o->oHealth ) << 6);
            break;
    }
}

void bhv_bowser_init(void) {
    s32 level;
    firstAttack = 0;
    lastAttack = 0;
    // Set "reaction" value
    // It goes true when Bowser is a non-walking state
    o->oBowserIsReacting = TRUE;
    // Set no transparency opacity
    o->oOpacity = 255;
    o->oBowserTargetOpacity = 255;
    // Set Bowser B-param depending of the stage
    if (gCurrLevelNum == LEVEL_BOWSER_2) {
        level = BOWSER_BP_BITFS;
    } else if (gCurrLevelNum == LEVEL_BOWSER_3) {
        level = BOWSER_BP_BITS;
    } else { // LEVEL_BOWSER_1
        level = BOWSER_BP_BITDW;
    }
    sActionCountdown = 60;
    o->oBehParams2ndByte = level;
    // Set health and rainbow light depending of the level
    
    o->oHealth = 3;
    // Start camera event, this event is not defined so maybe
    // the "start arena" cutscene was originally called this way
    cur_obj_start_cam_event(o, CAM_EVENT_BOWSER_INIT);
    o->oAction = 5;
    // Set eyes status
    o->oBowserEyesTimer = 0;
    o->oBowserEyesShut = FALSE;
}

Gfx *geo_update_body_rot_from_parent(s32 callContext, UNUSED struct GraphNode *node, Mat4 mtx) {
    if (callContext == GEO_CONTEXT_RENDER) {
        struct Object *obj = (struct Object *) gCurGraphNodeObject;
        if (obj->prevObj != NULL) {
            obj_update_pos_from_parent_transformation(mtx, obj->prevObj);
            obj_set_gfx_pos_from_pos(obj->prevObj);
        }
    }

    return NULL;
}

/**
 * Bowser's eyes Geo-Switch-Case IDs, defined from Mario's POV
 */
enum BowserEyesGSCId {
    /*0x00*/ BOWSER_EYES_OPEN,
    /*0x01*/ BOWSER_EYES_HALF_CLOSED,
    /*0x02*/ BOWSER_EYES_CLOSED,
    /*0x03*/ BOWSER_EYES_LEFT,
    /*0x04*/ BOWSER_EYES_FAR_LEFT,
    /*0x05*/ BOWSER_EYES_RIGHT,
    /*0x06*/ BOWSER_EYES_FAR_RIGHT,
    /*0x07*/ BOWSER_EYES_DERP, // unused
    /*0x08*/ BOWSER_EYES_CROSS, // unused
    /*0x08*/ BOWSER_EYES_RESET // set eyes back to open
};

/**
 * Controls Bowser's eye open stage, including blinking and look directions
 */
void bowser_open_eye_switch(struct Object *obj, struct GraphNodeSwitchCase *switchCase) {
    s32 eyeCase;
    s16 angleFromMario;

    angleFromMario = abs_angle_diff(obj->oMoveAngleYaw, obj->oAngleToMario);
    eyeCase = switchCase->selectedCase;

    switch (eyeCase) {
        case BOWSER_EYES_OPEN:
            // Mario is in Bowser's field of view
            if (angleFromMario > 0x2000) {
                if (obj->oAngleVelYaw > 0) {
                    switchCase->selectedCase = BOWSER_EYES_RIGHT;
                }
                if (obj->oAngleVelYaw < 0) {
                    switchCase->selectedCase = BOWSER_EYES_LEFT;
                }
            }
            // Half close, start blinking
            if (obj->oBowserEyesTimer > 50) {
                switchCase->selectedCase = BOWSER_EYES_HALF_CLOSED;
            }
            break;

        case BOWSER_EYES_HALF_CLOSED:
            // Close, blinking
            if (obj->oBowserEyesTimer > 2) {
                switchCase->selectedCase = BOWSER_EYES_CLOSED;
            }
            break;

        case BOWSER_EYES_CLOSED:
            // Reset blinking
            if (obj->oBowserEyesTimer > 2) {
                switchCase->selectedCase = BOWSER_EYES_RESET;
            }
            break;

        case BOWSER_EYES_RESET:
            // Open, no longer blinking
            if (obj->oBowserEyesTimer > 2) {
                switchCase->selectedCase = BOWSER_EYES_OPEN;
            }
            break;

        case BOWSER_EYES_RIGHT:
            // Look more on the right if angle didn't change
            // Otherwise, look at the center (open)
            if (obj->oBowserEyesTimer > 2) {
                switchCase->selectedCase = BOWSER_EYES_FAR_RIGHT;
                if (obj->oAngleVelYaw <= 0) {
                    switchCase->selectedCase = BOWSER_EYES_OPEN;
                }
            }
            break;

        case BOWSER_EYES_FAR_RIGHT:
            // Look close right if angle was drastically changed
            if (obj->oAngleVelYaw <= 0) {
                switchCase->selectedCase = BOWSER_EYES_RIGHT;
            }
            break;

        case BOWSER_EYES_LEFT:
            // Look more on the left if angle didn't change
            // Otherwise, look at the center (open)
            if (obj->oBowserEyesTimer > 2) {
                switchCase->selectedCase = BOWSER_EYES_FAR_LEFT;
                if (obj->oAngleVelYaw >= 0) {
                    switchCase->selectedCase = BOWSER_EYES_OPEN;
                }
            }
            break;

        case BOWSER_EYES_FAR_LEFT:
            // Look close left if angle was drastically changed
            if (obj->oAngleVelYaw >= 0) {
                switchCase->selectedCase = BOWSER_EYES_LEFT;
            }
            break;

        default:
            switchCase->selectedCase = BOWSER_EYES_OPEN;
    }

    // Reset timer if eye case has changed
    if (switchCase->selectedCase != eyeCase) {
        obj->oBowserEyesTimer = -1;
    }
}

/**
 * Geo switch for controlling the state of Bowser's eye direction and open/closed
 * state. Checks whether oBowserEyesShut is TRUE and closes eyes if so and processes
 * direction otherwise.
 */
Gfx *geo_switch_bowser_eyes(s32 callContext, struct GraphNode *node, UNUSED Mat4 *mtx) {
    struct Object *obj = (struct Object *) gCurGraphNodeObject;
    struct GraphNodeSwitchCase *switchCase = (struct GraphNodeSwitchCase *) node;

    if (callContext == GEO_CONTEXT_RENDER) {
        if (gCurGraphNodeHeldObject != NULL) {
            obj = gCurGraphNodeHeldObject->objNode;
        }
        if (obj->oBowserEyesShut) { // eyes closed, blinking
            switchCase->selectedCase = BOWSER_EYES_CLOSED;
        } else { // eyes open, handle eye looking direction
            bowser_open_eye_switch(obj, switchCase);
        }

        obj->oBowserEyesTimer++;
    }

    return NULL;
}
Gfx *geo_bits_bowser_coloring(s32 callContext, struct GraphNode *node, UNUSED s32 context) {
    Gfx *gfxHead = NULL;

    if (callContext == GEO_CONTEXT_RENDER) {
        struct Object *obj = (struct Object *) gCurGraphNodeObject;
        struct GraphNodeGenerated *graphNode = (struct GraphNodeGenerated *) node;
        if (gCurGraphNodeHeldObject != NULL) {
            obj = gCurGraphNodeHeldObject->objNode;
        }

        // Set layers if object is transparent or not
        if (obj->oOpacity == 255) {
            SET_GRAPH_NODE_LAYER(graphNode->fnNode.node.flags, LAYER_OPAQUE);
        } else {
            SET_GRAPH_NODE_LAYER(graphNode->fnNode.node.flags, LAYER_TRANSPARENT);
        }
        Gfx *gfx = gfxHead = alloc_display_list(2 * sizeof(Gfx));
        // If TRUE, clear lighting to give rainbow color
        if (obj->oBowserRainbowLight) {
            gSPClearGeometryMode(gfx++, G_LIGHTING);
        }

        gSPEndDisplayList(gfx);
    }

    return gfxHead;
}
extern Collision bowser1_touhou1_collision[];
extern Collision bowser1_touhou2_collision[];
extern Collision bowser1_touhou3_collision[];
static Collision *TouHouCollisions[] = {
    bowser1_touhou1_collision,
    bowser1_touhou2_collision,
    bowser1_touhou3_collision,
};
s32 sTouHouAttackTable[][2] = {
    {40,60},
    {40,50},
    {40,60}
};
void bhv_tou_hou_init(void) {
    cur_obj_set_model(0xA0 + o->oBehParams2ndByte);
    obj_set_collision_data(o,TouHouCollisions[o->oBehParams2ndByte]);
    o->oCustom1 = sTouHouAttackTable[o->oBehParams2ndByte][0];
    o->oCustom2 = sTouHouAttackTable[o->oBehParams2ndByte][1];
    o->oCustom3 = (255 / o->oCustom1);
    o->oCustom4 = (200 / (o->oCustom2 - o->oCustom1));
}
void bhv_tou_hou(void) {

    
    if (o->oTimer >= o->oCustom1) {
        load_object_collision_model();
        o->oOpacity -= o->oCustom4 ;
    } else {
        o->oOpacity += o->oCustom3;
    }
    if (o->oTimer > o->oCustom2) {
        obj_mark_for_deletion(o);
    }
    
    switch (o->oBehParams2ndByte) {
        case 2:
            
            o->oFaceAngleYaw += 40;
            break;

    }
}
void bhv_powerball_widmo(void) {
    if (o->oTimer == 0) {
            o->oOpacity = 250;
            
        }
    o->oOpacity -= 4;
    if (o->oTimer >= 60) {
        obj_mark_for_deletion(o);
    }
}
Vec3f lastPos = { 0.0f,0.0f,0.0f};
void bhv_powerball(void) {
    float y_diff;
    
    int sound_repeating = 300 / (int) o->oForwardVel;
    if (o->oTimer % sound_repeating == 0) {
        cur_obj_play_sound_1(SOUND_AIR_BOWSER_SPIT_FIRE);
    }
    if (o->oTimer % 4 == 0 && o->oTimer > 0) {
        struct Object *ballin = spawn_object(o,0xC1,bhvPowerballWidmo);
         
        
        ballin->oPosX = lastPos[0];
        ballin->oPosY = lastPos[1];
        ballin->oPosZ = lastPos[2];
        lastPos[0] = o->oPosX;
        lastPos[1] = o->oPosY;
        lastPos[2] = o->oPosZ;
        
        
    } else if (o->oTimer == 0) {
        lastPos[0] = o->oPosX;
        lastPos[1] = o->oPosY;
        lastPos[2] = o->oPosZ;
    }
    switch (o->oAction) {
        case 0:
            
            o->oMoveAngleYaw = o->oAngleToMario;
            y_diff = o->oPosY - gMarioState->pos[1] - 200.0f;
            if (y_diff > 25.0f || y_diff < -25.0f) {
                o->oPosY -= y_diff / 20;
                
            }
            if (obj_check_if_collided_with_object(o,gMarioObject)) {
                if (gMarioState->action == ACT_JUMP_KICK || gMarioState->action == ACT_GROUND_POUND) {
                    o->oAction = 1;
                } else {
                    destroy_platforms();
                    struct Object *toxic = cur_obj_nearest_object_with_behavior(bhvToxicDamagePlatform);
                    struct Object *bowser = cur_obj_nearest_object_with_behavior(bhvToxicBowser);
                    bowser->oAction = 0;
                    sActionCountdown = 60;
                    
                    if (toxic != NULL) {
                        toxic->oCustom1 = 1;
                    }
                    
                    mark_obj_for_deletion(o);
                    gMarioState->action = ACT_HARD_BACKWARD_AIR_KB;
                    gMarioState->health -= 400;
                }
                
            }
            break;
        case 1:
            
            
            struct Object *bowser = cur_obj_nearest_object_with_behavior(bhvToxicBowser);
            o->oMoveAngleYaw = obj_angle_to_object(o,bowser);
            y_diff = o->oPosY - bowser->oPosY;
            if (y_diff > 25.0f || y_diff < -25.0f) {
                o->oPosY -= y_diff / 20;
                
            }
            if (dist_between_objects(o,bowser) < 100.0f) {
                o->oHealth--;
                if (o->oHealth < bowser->oHealth) {
                    destroy_platforms();
                    obj_mark_for_deletion(o);
                    bowser->oHealth--;
                    sActionCountdown = 90;
                    bowser->oAction = 3;
                    
                    struct Object *toxic = cur_obj_nearest_object_with_behavior(bhvToxicDamagePlatform);
                    if (toxic != NULL) {
                        toxic->oCustom1 = 1;
                    }
                } else { // bouncing back
                    bowser->oSubAction = 1;
                    o->oAction = 0;
                    o->oForwardVel += 15.0f;
                }
            }
            break;
    }
}
extern const Collision bowser1_platformBroken_collision[];
void bhv_bowser_platform(void) {
    int destroy = 0;
    if (o->oCustom1) {
        if (o->oTimer > 180) {
            destroy = 1;
        }
    } else if (o->oCustom2) {
        destroy = 1;
    }
    switch (o->oAction) {
        case 0:
            o->oForwardVel -= 5.0f;
            if (o->oForwardVel < 0.0f) {
                o->oForwardVel = 0.0f;
                o->oAction = 1;
            }
            break;
        case 1:
            load_object_collision_model();
            if (destroy) {
                o->oAction = 2;
                cur_obj_set_model(0xC3);
                obj_set_collision_data(o,bowser1_platformBroken_collision);
                if (o->oBehParams2ndByte == 0) {
                    cur_obj_play_sound_1(SOUND_GENERAL_BOWSER_PLATFORM_FALL);
                }
            }
            break;
        case 2:
            o-> oPosY -= o->oVelY;
            o->oVelY += 5.0f;
            if (o->oTimer > 60) {
                obj_mark_for_deletion(o);
            }
            break;
    }
}
void bhv_toxic_collision(void) {
    if (o->oTimer % 30 == 0) {
        cur_obj_play_sound_1(SOUND_GENERAL_MOVING_WATER);
    }
    o->oFaceAngleYaw += 0x0080;
    
    switch (o->oAction) {
        case 0:
            if (o->oOpacity != 255) {
                o->oOpacity += 5;
            } 
            load_object_collision_model();
            break;
        case 1:
            if (o->oOpacity != 0) {
                o->oOpacity -= 5;
            } else {
                obj_mark_for_deletion(o);
            }
            break;
    }
    
    if (o->oCustom1) {
        o->oAction = 1;
    }
}