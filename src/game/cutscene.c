#include "camera.h"

#include "cutscene.h"
#include "engine/math_util.h"
static struct CutsceneCamera sCutsceneCam;
struct CutsceneCamera *gCutsceneCam = &sCutsceneCam;
int counter1 = 0;
void initialize_cutscene(void) {
    gCamera->cutscene = 255;
    
}
f32 sCutsceneSplineProgress;

s16 test_value = 999;
s16 sCutsceneProgressSpline;
void focus_cam_on_actor(struct Object *point) {
    gCutsceneCam->focus[0] = point->oPosX;
    gCutsceneCam->focus[1] = point->oPosY;
    gCutsceneCam->focus[2] = point->oPosZ;
}
#include "level_update.h"
#include "mario_actions_cutscene.h"
void freeze_mario(void) {
    gMarioState->action = ACT_IDLE;
    gMarioState->pos[1] = gMarioState->floorHeight;
    set_mario_npc_dialog(MARIO_DIALOG_LOOK_UP);
}
void end_cutscene(void) {
    gCamera->cutscene = 0;
    set_mario_npc_dialog(MARIO_DIALOG_STATUS_NONE);
    gMarioState->action = ACT_IDLE;
    gCutsceneCam->timer = 0;
    sCutsceneProgressSpline = 0;
    sCutsceneSplineProgress = 0;
}
ALWAYS_INLINE void reset_cutscene(void) {
    gCutsceneCam->timer = 0;
    sCutsceneProgressSpline = 0;
    sCutsceneSplineProgress = 0;
}
s32 move_point_along_spline(Vec3f *vector, struct CutsceneSplinePoint spline[], s16 *splineSegment, f32 *progress) {
    
    s32 finished = FALSE;
    Vec3f controlPoints[4];
    s32 i = 0;
    f32 u = *progress;
    f32 progressChange;
    f32 firstSpeed = 0;
    f32 secondSpeed = 0;
    s32 segment = *splineSegment;
    
    if (spline[segment].index == -1 || spline[segment + 1].index == -1 || spline[segment + 2].index == -1) {
        
        return 1;
    }
    
    *progress += 1.0f / spline[*splineSegment].speed;
    if (*progress > 1.0f) {
        *progress = 0;
        *splineSegment += 1;
    }
    
    for (i = 0; i < 4; i++) {
        controlPoints[i][0] = spline[segment + i].point[0];
        controlPoints[i][1] = spline[segment + i].point[1];
        controlPoints[i][2] = spline[segment + i].point[2];
    }
    Vec3f temp_point = {0.0f, 1000.0f,0.0f};
    
    f32 B[4];
    if (u > 1.0f) u = 1.0f;

    register f32 nu = 1.0f - u;
    register f32 su = sqr(u);
    register f32 hcu = (su * u) / 2.0f;

    B[0] = (nu * nu * nu) / 6.0f;
    B[1] = hcu - su + (2.0f / 3.0f);
    B[2] = -hcu + (su / 2.0f) + (u / 2.0f) + (1.0f / 6.0f);
    B[3] =  hcu / 3.0f;

    (*vector)[0] =  (B[0] * controlPoints[0][0]) + (B[1] * controlPoints[1][0]) + (B[2] * controlPoints[2][0]) + (B[3] * controlPoints[3][0]);
    (*vector)[1] =  (B[0] * controlPoints[0][1]) + (B[1] *  controlPoints[1][1]) + (B[2] * controlPoints[2][1]) + (B[3] * controlPoints[3][1]);
    
    (*vector)[2] = (B[0] *controlPoints[0][2]) + (B[1] * controlPoints[1][2]) + (B[2] * controlPoints[2][2]) + (B[3] * controlPoints[3][2]);
    
    


    return finished;
}
