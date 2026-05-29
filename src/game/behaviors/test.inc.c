#include "src/game/cutscene.h"
struct CutsceneSplinePoint cutscene1[] = {
	{ 0, 50, { -2225, 303, -753 }},
	{ 1, 50, { -2225, 303, -377 }},
	{ 2, 50, { -2225, 303, 579 }},
	{ 3, 50, { -1534, 303, 725 }},
	{ 4, 50, { -1535, 283, 226 }},
	{ 5, 50, { -1505, 232, -142 }},
	{ -1, 1, { -1457, 226, -549 }},
};
struct CutsceneSplinePoint cutscene_left[] = {
	{ 0, 50, { -982, 267, -158 }},
	{ 1, 50, { -1138, 267, 184 }},
	{ 2, 50, { -1535, 267, 1054 }},
	{ 3, 50, { -966, 267, 1473 }},
	{ 4, 50, { -760, 248, 1018 }},
	{ 5, 50, { -581, 196, 696 }},
	{ -1, -1, { -368, 190, 345 }},
};
struct CutsceneSplinePoint cutscene_right[] = {
	{ 0, 50, { -85, 267, -412 }},
	{ 1, 50, { -311, 267, -712 }},
	{ 2, 50, { -886, 267, -1476 }},
	{ 3, 50, { -1526, 267, -1177 }},
	{ 4, 50, { -1225, 248, -779 }},
	{ 5, 50, { -1028, 196, -467 }},
	{ -1, 50, { -821, 190, -113 }},
};


void cutscene_tester_loop(void) {
    return;
    initialize_cutscene();   
    print_text_fmt_int(10,10,"%d",o->oTimer);
    move_point_along_spline(gCutsceneCam->pos,cutscene1,&sCutsceneProgressSpline,&sCutsceneSplineProgress);
    gCutsceneCam->pos[1] = 1000.0f;
 
}

void test_npc_loop(void) {
    if (obj_check_if_collided_with_object(o,gMarioObject) && !o->oAction) {
        o->oAction = 1;
        gCutsceneCam->segment = 0;
        gCutsceneCam->timer = 0;
        
    } else if (!obj_check_if_collided_with_object(o,gMarioObject)) {
        o->oAction = 0;
        
    }
    if (o->oAction != 1) {
        return;
    }
    int timer = gCutsceneCam->timer;
    print_text_fmt_int(10,50,"%d",timer);
    switch (gCutsceneCam->segment) {
        case 0:
            if (timer == 0) {
                cur_obj_init_animation(0);
                initialize_cutscene();
                freeze_mario();
                focus_cam_on_actor(o);
            }
            else if (timer < 200) {
                move_point_along_spline(gCutsceneCam->pos,cutscene1,&sCutsceneProgressSpline,&sCutsceneSplineProgress);
            } else if (timer == 200) {
                create_dialog_box_with_response(DIALOG_000);
            } else if (gDialogResponse){
                reset_cutscene();
                 if (gDialogResponse == DIALOG_RESPONSE_YES) {
                    gCutsceneCam->segment = 1;
                    gDialogResponse = 0;
                    
                 } else if (gDialogResponse == DIALOG_RESPONSE_NO) {
                    gCutsceneCam->segment = 2;
                    gDialogResponse = 0;
                    
                 }
                 return;

            }
            gCutsceneCam->timer++;
            
            break;
        case 1:
            cur_obj_init_animation(1);
            if (timer == 1) {
                initialize_cutscene();
            
            } else if (timer < 150) {
                create_dialog_box(DIALOG_001);    
                move_point_along_spline(gCutsceneCam->pos,cutscene_left,&sCutsceneProgressSpline,&sCutsceneSplineProgress);
            }
            if (gDialogResponse ) {
                gCutsceneCam->segment = 3;
                gDialogResponse = 0;
                reset_cutscene();
                return;
                
            }
            gCutsceneCam->timer++;
            break;
        case 2:
            cur_obj_init_animation(2);
            if (timer == 0) {
                initialize_cutscene();
                
            } else if (timer < 150) {
                create_dialog_box(DIALOG_002);
                move_point_along_spline(gCutsceneCam->pos,cutscene_right,&sCutsceneProgressSpline,&sCutsceneSplineProgress);
            }
            if (gDialogResponse) {
                gCutsceneCam->segment = 3;
                gDialogResponse = 0;
                gCutsceneCam->timer = 0;
                return;
            }
            gCutsceneCam->timer++;
            break;
        case 3:
            if (timer == 0) {
                    initialize_cutscene();
                    freeze_mario();
                    focus_cam_on_actor(o);
                    
                }
                else if (timer == 10) {
                    create_dialog_box_with_response(DIALOG_003);
                }
                else if (timer < 200) {
                    move_point_along_spline(gCutsceneCam->pos,cutscene1,&sCutsceneProgressSpline,&sCutsceneSplineProgress);
                } else if (timer == 200) {
                    
                }
                if (gDialogResponse){
                    
                    if (gDialogResponse == DIALOG_RESPONSE_YES) {
                        end_cutscene();
                        
                        o->oAction = 2;
                        gDialogResponse = 0;
                        
                    } else if (gDialogResponse == DIALOG_RESPONSE_NO) {
                        gCutsceneCam->segment = 0;
                        reset_cutscene();
                        gDialogResponse = 0;
                        
                    }
                    return;

                }
                gCutsceneCam->timer++;
            break;
    }
    
}
void warp_hitboxes_debug_loop(void) {
    
}