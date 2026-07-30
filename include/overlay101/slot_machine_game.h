#ifndef POKEPLATINUM_OVERLAY101_SLOT_MACHINE_GAME_H
#define POKEPLATINUM_OVERLAY101_SLOT_MACHINE_GAME_H

#include "overlay101/slot_machine_decl.h"

#include "enums.h"

void ov101_021D1A28(SlotMachine *param0);
void ov101_021D1A4C(SlotMachine *param0);
int ov101_021D1AAC(SlotMachine *param0);
SlotSymbol SlotMachine_GetReelSymbolAtOffset(SlotMachine *param0, SlotReel param1, int param2);
SlotSymbol SlotMachine_GetVisibleReelSymbol(SlotMachine *param0, SlotReel param1, int param2);

#endif // POKEPLATINUM_OVERLAY101_SLOT_MACHINE_GAME_H
