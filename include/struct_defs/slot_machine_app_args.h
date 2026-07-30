#ifndef POKEPLATINUM_STRUCT_DEFS_SLOT_MACHINE_APP_ARGS_H
#define POKEPLATINUM_STRUCT_DEFS_SLOT_MACHINE_APP_ARGS_H

#include "game_records.h"

typedef struct {
    int *coins;
    int machineClass;
    GameRecords *records;
    int maxBonusRoundStreak;
    int msgBoxFrame;
} SlotMachineAppArgs;

#endif // POKEPLATINUM_STRUCT_DEFS_SLOT_MACHINE_APP_ARGS_H
