#ifndef POKEPLATINUM_OVERLAY101_SLOT_REEL_CONTROLLER_H
#define POKEPLATINUM_OVERLAY101_SLOT_REEL_CONTROLLER_H

#include "overlay101/slot_machine_decl.h"

#include "enums.h"
#include "sys_task_manager.h"

typedef struct {
    u32 unk_00;
    int unk_04;
    fx32 unk_08;
    int unk_0C;
    SlotReel unk_10;
    int unk_14;
    int unk_18;
    SysTask *unk_1C;
    SlotMachine *unk_20;
} SlotReelController;

#endif // POKEPLATINUM_OVERLAY101_SLOT_REEL_CONTROLLER_H
