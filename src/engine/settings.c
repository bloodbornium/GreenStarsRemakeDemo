
#include "src/game/emutest.h"
#include "src/buffers/buffers.h"
int isGoodEmulator;
int infDrawDist;
void initSettings(void) {
    isGoodEmulator = !(gEmulator & (EMU_CONSOLE | EMU_ARES));
    
    if (isGoodEmulator) {
        infDrawDist = gSaveBuffer.menuData.drawDistance;
    }
    
}