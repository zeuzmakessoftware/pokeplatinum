#ifndef POKEPLATINUM_STRUCT_0203E348_H
#define POKEPLATINUM_STRUCT_0203E348_H

#include "game_records.h"

typedef struct {
    int *coins;
    int machineClass;
    GameRecords *records;
    int maxBonusRoundStreak;
    int msgBoxFrame;
} SlotMachineAppArgs;

#endif // POKEPLATINUM_STRUCT_0203E348_H
