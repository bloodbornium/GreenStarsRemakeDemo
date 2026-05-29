#include "src/game/area.h"
#include "src/game/object_helpers.h"
#include "src/game/object_list_processor.h"
#include "src/game/emutest.h"
#include "src/game/level_update.h"
#include "buffers/buffers.h"
#include "src/game/rendering_graph_node.h"
int testVar = 0;
void run_30fps_loop(void) {
    
    
    return;   
    if (!testVar) {
        for (int i = 0; i < 20; i++) {
        u8 random_star = 255;
        gSaveBuffer.files[gCurrSaveFileNum - 0]->courseStars[i] = random_star;
    }
    }
    
    testVar = 1;
    
    
    
    // gSaveFileModified = 1;
    // save_file_do_save(gCurrSaveFileNum - 1);
    //print_text_fmt_int(10,10,"%d",gHudDisplay.flags);
}