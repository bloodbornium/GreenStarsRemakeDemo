extern void initialize_cutscene(void);
struct CutsceneCamera {
    Vec3f pos;
    Vec3f focus;
    int timer;
    int segment;
};
extern struct CutsceneCamera *gCutsceneCam;
s32 move_point_along_spline(Vec3f *vector, struct CutsceneSplinePoint spline[], s16 *splineSegment, f32 *progress);
void focus_cam_on_actor(struct Object *point);
void freeze_mario(void);
extern f32 sCutsceneSplineProgress;
extern s16 sCutsceneProgressSpline;
void freeze_mario(void);
void end_cutscene(void);
void reset_cutscene(void);