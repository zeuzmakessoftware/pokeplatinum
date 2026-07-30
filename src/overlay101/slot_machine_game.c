#include "overlay101/slot_machine_game.h"

#include <nitro.h>
#include <string.h>

#include "constants/species.h"

#include "overlay101/slot_machine_specific_ball_chance.h"
#include "overlay101/slot_machine_bonus_payouts.h"
#include "overlay101/slot_machine_red_moon_chance.h"
#include "overlay101/slot_machine_regular_outcome_chance.h"
#include "overlay101/slot_machine_clefairy_minor_outcome_chance.h"
#include "overlay101/slot_machine_normal_payouts.h"
#include "overlay101/slot_machine_clefairy_repeat_chance.h"
#include "overlay101/slot_machine_white_moon_chance.h"
#include "overlay101/slot_machine_repeat_chance_decay.h"
#include "overlay101/slot_machine_regular_outcome_weights.h"
#include "overlay101/slot_machine_clefairy_minor_outcome_weights.h"
#include "overlay101/slot_machine_reel_symbols.h"
#include "overlay101/slot_machine_clefairy_animation_weights.h"
#include "overlay101/slot_machine_clefairy_profile_weights.h"
#include "overlay101/slot_machine_bonus_transition_weights.h"
#include "overlay101/slot_machine_main.h"
#include "overlay101/slot_machine_visuals.h"
#include "overlay101/slot_machine.h"
#include "overlay101/slot_reel_controller.h"
#include "overlay101/struct_ov101_021D4714.h"
#include "overlay101/struct_ov101_021D4764.h"
#include "overlay101/struct_ov101_021D4F58.h"
#include "overlay101/slot_outcome_chances.h"
#include "overlay101/struct_ov101_021D9784.h"
#include "overlay101/clefairy_profile_chance.h"
#include "overlay101/struct_ov101_021D9AE4.h"

#include "bg_window.h"
#include "enums.h"
#include "heap.h"
#include "math_util.h"
#include "overworld_anim_manager.h"
#include "sound_playback.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"

typedef struct {
    u16 unk_00_0 : 5;
    u16 unk_00_5 : 5;
    u16 unk_00_10 : 5;
    u16 unk_00_15 : 1;
} UnkStruct_ov101_021D4EC0;

typedef struct {
    u32 unk_00[3];
    UnkEnum_ov101_021D679C unk_0C[3];
} UnkStruct_ov101_021D87A8;

typedef struct {
    UnkEnum_ov101_021D4F58 unk_00;
    u32 unk_04;
    SlotMachine *unk_08;
} UnkStruct_ov101_021D5068;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    UnkEnum_ov101_021D4F58 unk_10;
    u32 unk_14;
    fx32 unk_18;
    SlotMachine *unk_1C;
    UnkStruct_ov101_021D4F58 *unk_20;
} UnkStruct_ov101_021D505C;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    fx32 unk_0C;
    UnkEnum_ov101_021D4F58 unk_10;
    fx32 unk_14[5];
    SlotMachine *unk_28;
    UnkStruct_ov101_021D4F58 *unk_2C;
} UnkStruct_ov101_021D5388;

typedef struct {
    u32 unk_00;
    fx32 unk_04;
    fx32 unk_08;
    fx32 unk_0C;
} UnkStruct_ov101_021D8938;

typedef struct {
    int unk_00;
    fx32 unk_04;
    int unk_08;
    SlotMachine *unk_0C;
} UnkStruct_ov101_021D53B0;

static void SlotMachine_RandomizeInitialReels(SlotMachine *param0);
static void ov101_021D2B8C(SlotMachine *param0);
static void ov101_021D2BC0(SlotMachine *param0);
static void ov101_021D2BDC(SlotMachine *param0, SlotReel param1);
static void ov101_021D2BF4(SlotMachine *param0, SlotReel param1);
static int ov101_021D2C04(SlotMachine *param0, SlotReel param1);
static void ov101_021D2C10(SysTask *param0, void *param1);
static int ov101_021D2D88(SlotReelController *param0, SlotMachine *param1);
static int ov101_021D2DC0(SlotReelController *param0, SlotMachine *param1);
static int ov101_021D2DE0(SlotReelController *param0, SlotMachine *param1);
static int ov101_021D2E1C(SlotReelController *param0, SlotMachine *param1);
static int ov101_021D2E58(SlotReelController *param0, SlotMachine *param1);
static int ov101_021D2E94(SlotReelController *param0, SlotMachine *param1, SlotSymbol param2);
static int ov101_021D2FAC(SlotReelController *param0, SlotMachine *param1, SlotSymbol param2);
static int ov101_021D32EC(SlotReelController *param0, SlotMachine *param1, SlotSymbol param2);
static int ov101_021D3394(SlotReelController *param0, SlotMachine *param1, SlotSymbol param2);
static int ov101_021D3738(SlotReelController *param0, SlotMachine *param1, SlotSymbol param2);
static void ov101_021D3780(SlotReelController *param0, SlotMachine *param1);
static void ov101_021D3830(SlotReelController *param0, SlotMachine *param1);
static int ov101_021D3AF0(SlotMachine *param0, int param1);
static int ov101_021D3B34(SlotMachine *param0, int param1, SlotSymbol param2);
static int ov101_021D3B50(SlotReelController *param0, SlotMachine *param1, int param2);
static int ov101_021D3C9C(SlotReelController *param0, SlotMachine *param1, int param2);
static int ov101_021D3DD4(SlotReelController *param0, SlotMachine *param1, int param2);
static int ov101_021D3F0C(SlotReelController *param0, SlotMachine *param1, int param2);
static int ov101_021D3F58(SlotReelController *param0, SlotMachine *param1, int param2);
static int ov101_021D3FA0(SlotReelController *param0, SlotMachine *param1, int param2);
static int ov101_021D38E4(SlotMachine *param0);
static int ov101_021D38FC(SlotReelController *param0, SlotMachine *param1);
static int ov101_021D394C(SlotReelController *param0, SlotMachine *param1, int *param2, int *param3, int *param4);
static void SlotMachine_AdvanceReel(SlotMachine *param0, SlotReel param1, fx32 param2);
static fx32 SlotMachine_AdvanceReelToBoundary(SlotMachine *param0, SlotReel param1, fx32 param2);
static u32 SlotMachine_RollPercent(SlotMachine *param0);
static int SlotMachine_TakeWeightedOutcome(u32 param0, u32 *param1);
static int SlotMachine_RollRegularOutcome(SlotMachine *param0);
static int SlotMachine_SelectRegularOutcome(SlotMachine *param0);
static int SlotMachine_ShouldUseSpecificBall(SlotMachine *param0);
static void SlotMachine_SelectClefairyProfile(SlotMachine *param0);
static void SlotMachine_SelectClefairyAnimation(SlotMachine *param0);
static int SlotMachine_RollClefairyMinorOutcome(SlotMachine *param0);
static void SlotMachine_SelectClefairySpinOutcome(SlotMachine *param0);
static int SlotMachine_RollRedMoon(SlotMachine *param0);
static int SlotMachine_RollWhiteMoon(SlotMachine *param0);
static int SlotMachine_RollBonusContinuation(SlotMachine *param0);
static void SlotMachine_ApplyRepeatChanceDecay(SlotMachine *param0);
static BonusTransition SlotMachine_SelectBonusTransition(SlotMachine *param0);
static void SlotMachine_ChooseBonusStopOrder(SlotMachine *param0);
static void ov101_021D45C4(SlotMachine *param0);
static void ov101_021D45E8(SlotMachine *param0);
static void ov101_021D45F8(SlotMachine *param0);
static int ov101_021D460C(SlotMachine *param0);
static void ov101_021D4614(SysTask *param0, void *param1);
static void ov101_021D4714(UnkStruct_ov101_021D4714 *param0);
static void ov101_021D4764(SlotMachine *param0);
static void ov101_021D4788(SlotMachine *param0);
static void ov101_021D4798(SlotMachine *param0, u32 param1);
static int ov101_021D47AC(SlotMachine *param0);
static void ov101_021D47B4(SlotMachine *param0);
static void ov101_021D47F0(SlotMachine *param0);
static void ov101_021D4D38(SlotMachine *param0);
static void ov101_021D4EA4(SlotMachine *param0);
static void ov101_021D4EA8(NNSG2dPaletteData *param0, int param1, u16 *param2);
static void ov101_021D4EC0(u16 param0, u16 param1, u16 param2, u16 *param3);
static void ov101_021D4F18(const u16 *param0, const u16 *param1, u16 param2, u16 *param3);
static void ov101_021D4F40(SlotMachine *param0, u32 param1, int param2, u16 *param3);
static void ov101_021D4F58(SlotMachine *param0, UnkEnum_ov101_021D4F58 param1);
static void ov101_021D4F78(SlotMachine *param0, UnkEnum_ov101_021D4F58 param1);
static void ov101_021D4FB8(SlotMachine *param0, UnkEnum_ov101_021D4F58 param1);
static void ov101_021D4FF8(SlotMachine *param0);
static void ov101_021D5010(SlotMachine *param0);
static OverworldAnimManager *ov101_021D5028(SlotMachine *param0, UnkEnum_ov101_021D4F58 param1, u32 param2);
static int ov101_021D505C(OverworldAnimManager *param0);
static void ov101_021D5200(SlotMachine *param0);
static void ov101_021D5244(SlotMachine *param0);
static void ov101_021D53B0(SlotMachine *param0);
static void ov101_021D53D4(SlotMachine *param0);
static void ov101_021D53F8(SlotMachine *param0, int param1);
static int ov101_021D55F8(u32 param0);
static SlotSymbol SlotMachine_GetSelectedSymbol(u32 param0);
static SlotSymbol SlotMachine_CheckTopPayline(SlotMachine *param0);
static SlotSymbol SlotMachine_CheckMiddlePayline(SlotMachine *param0);
static SlotSymbol SlotMachine_CheckBottomPayline(SlotMachine *param0);
static SlotSymbol SlotMachine_CheckDownDiagonal(SlotMachine *param0);
static SlotSymbol SlotMachine_CheckUpDiagonal(SlotMachine *param0);
static SlotSymbol SlotMachine_FindWinningLines(SlotMachine *param0, u32 param1, u32 *param2);
static SlotSymbol SlotMachine_FindBonusReplay(SlotMachine *param0, u32 param1, u32 *param2);
static SlotBall SlotMachine_GetBallForOutcome(u32 param0);
static void SlotMachine_ResetStopOrder(SlotMachine *param0);
static void SlotMachine_RecordStopButton(SlotMachine *param0, u32 param1);
static int SlotMachine_StoppedLeftToRight(SlotMachine *param0);
static int SlotMachine_FollowedClefairyOrder(SlotMachine *param0);
static void ov101_021D58F4(SlotMachine *param0, SlotReel param1);
static void ov101_021D5938(SlotMachine *param0, SlotReel param1);
static u32 SlotMachine_CalculatePayout(SlotMachine *param0);
static void ov101_021D4824(SysTask *param0, void *param1);
static void ov101_021D542C(SysTask *param0, void *param1);
static void ov101_021D548C(SysTask *param0, void *param1);
static void ov101_021D54EC(SysTask *param0, void *param1);

static const UnkStruct_ov101_021D87A8 Unk_ov101_021D87A8[6];
static const int Unk_ov101_021D8740[3][2];
static int (*const Unk_ov101_021D8838[64])(SlotMachine *);
static int (*const Unk_ov101_021D86C4[5])(SlotReelController *, SlotMachine *);
static int (*const *const Unk_ov101_021D8774[13])(UnkStruct_ov101_021D4764 *);

void ov101_021D1A28(SlotMachine *param0)
{
    SlotMachine_RandomizeInitialReels(param0);
    ov101_021D2B8C(param0);
    ov101_021D45C4(param0);
    ov101_021D4764(param0);
    ov101_021D4D38(param0);
}

void ov101_021D1A4C(SlotMachine *param0)
{
    ov101_021D2BC0(param0);
    ov101_021D45E8(param0);
    ov101_021D4788(param0);
    ov101_021D4EA4(param0);
}

static void SlotMachine_RandomizeInitialReels(SlotMachine *param0)
{
    int v0, v1;
    fx32 v2;

    for (v0 = 0; v0 < 3; v0++) {
        v1 = (int)LCRNG_Next() % 21;
        param0->reelSymbolIndices[v0] = v1;
        param0->reelPositions[v0] = (FX32_ONE * (21 * 32)) - (FX32_ONE * ((v1) * 32));
        param0->reelPositions[v0] %= (FX32_ONE * (21 * 32));
    }
}

int ov101_021D1AAC(SlotMachine *param0)
{
    int v0;

    do {
        v0 = Unk_ov101_021D8838[param0->unk_00](param0);
    } while (v0 == 1);

    if (v0 == 2) {
        return 1;
    }

    return 0;
}

static int ov101_021D1AD0(SlotMachine *param0)
{
    param0->payout = 0;
    param0->unk_68 = 0;
    param0->reelSpeed = (FX32_ONE * 16);
    param0->outcomeFlags = 0;
    param0->unk_08 = 0;
    param0->unk_00 = 1;

    ov101_021D5938(param0, 0);
    ov101_021D5938(param0, 1);
    ov101_021D5938(param0, 2);
    ov101_021D4FF8(param0);
    ov101_021D5200(param0);

    if (param0->coins == 0) {
        param0->unk_00 = 60;
        param0->unk_04 = 63;
    } else if (param0->coins < 3) {
        param0->unk_00 = 59;
        param0->unk_04 = 63;
    } else if (param0->coins >= 50000) {
        param0->unk_00 = 61;
        param0->unk_04 = 1;
    }

    return 1;
}

static int ov101_021D1B40(SlotMachine *param0)
{
    if (ov101_021D55F8(PAD_BUTTON_START) != 0) {
        ov101_021D5244(param0);
        param0->unk_00 = 63;
        return 0;
    }

    if (ov101_021D55F8(PAD_BUTTON_X) != 0) {
        param0->coins -= 3;
        param0->unk_45C += 3;
        param0->unk_00 = 2;

        Sound_PlayEffect(SEQ_SE_DP_ZUKAN02);
        ov101_021D5244(param0);
        ov101_021D5010(param0);

        return 0;
    }

    return 0;
}

static int ov101_021D1B9C(SlotMachine *param0)
{
    if (ov101_021D55F8(PAD_BUTTON_START) != 0) {
        param0->coins += 3;
        param0->unk_00 = 63;
        return 0;
    }

    if (ov101_021D55F8(PAD_KEY_DOWN | PAD_BUTTON_X) != 0) {
        param0->unk_00 = 3;
        return 1;
    }

    return 0;
}

static int ov101_021D1BD0(SlotMachine *param0)
{
    SlotMachine_SelectRegularOutcome(param0);

    param0->unk_460++;
    param0->unk_464++;
    param0->fullReelSlipEnabled = 0;

    if (param0->outcomeFlags & (SLOT_OUTCOME_REPLAY | SLOT_OUTCOME_CLEFAIRY_REPLAY | SLOT_OUTCOME_PIKACHU | SLOT_OUTCOME_CLEFAIRY_PIKACHU)) {
        param0->fullReelSlipEnabled = 1;
    }

    param0->unk_30 = 0;

    if (param0->outcomeFlags != 0) {
        if (SlotMachine_ShouldUseSpecificBall(param0) == 0) {
            param0->unk_13C.unk_18 = SLOT_BALL_PREMIER_BALL;
        } else {
            param0->unk_13C.unk_18 = SlotMachine_GetBallForOutcome(param0->outcomeFlags);
            param0->unk_490++;
        }

        param0->unk_30 = 1;
        ov101_021D4798(param0, 1);
    }

    ov101_021D5938(param0, 0);
    ov101_021D5938(param0, 1);
    ov101_021D5938(param0, 2);
    ov101_021D5010(param0);

    ov101_021D2BDC(param0, 0);
    ov101_021D2BDC(param0, 1);
    ov101_021D2BDC(param0, 2);
    SlotMachine_ResetStopOrder(param0);

    param0->reelStates[0] = 1;
    param0->reelStates[1] = 1;
    param0->reelStates[2] = 1;
    param0->stateTimer = 0;
    param0->unk_00 = 4;

    Sound_PlayEffect(SEQ_SE_DP_OPEN2);

    return 1;
}

static int ov101_021D1C9C(SlotMachine *param0)
{
    param0->stateTimer += FX32_ONE;

    if (param0->stateTimer >= (FX32_ONE * 8)) {
        param0->stateTimer = 0;
        param0->unk_00 = 5;
        return 1;
    }

    return 0;
}

static int ov101_021D1CBC(SlotMachine *param0)
{
    u32 v0 = gSystem.pressedKeys;

    if ((param0->reelStates[0] == 1) && (v0 & PAD_BUTTON_Y)) {
        param0->reelStates[0] = 2;
        SlotMachine_RecordStopButton(param0, PAD_BUTTON_Y);

        if (SlotMachine_StoppedLeftToRight(param0) == 0) {
            param0->fullReelSlipEnabled = 0;
        }

        ov101_021D58F4(param0, 0);
        ov101_021D2BF4(param0, 0);
        Sound_PlayEffect(SEQ_SE_DP_UG_022);
    } else if ((param0->reelStates[1] == 1) && (v0 & PAD_BUTTON_B)) {
        param0->reelStates[1] = 2;

        SlotMachine_RecordStopButton(param0, PAD_BUTTON_B);

        if (SlotMachine_StoppedLeftToRight(param0) == 0) {
            param0->fullReelSlipEnabled = 0;
        }

        ov101_021D58F4(param0, 1);
        ov101_021D2BF4(param0, 1);
        Sound_PlayEffect(SEQ_SE_DP_UG_022);
    } else if ((param0->reelStates[2] == 1) && (v0 & PAD_BUTTON_A)) {
        param0->reelStates[2] = 2;
        SlotMachine_RecordStopButton(param0, PAD_BUTTON_A);

        if (SlotMachine_StoppedLeftToRight(param0) == 0) {
            param0->fullReelSlipEnabled = 0;
        }

        ov101_021D58F4(param0, 2);
        ov101_021D2BF4(param0, 2);
        Sound_PlayEffect(SEQ_SE_DP_UG_022);
    }

    if ((param0->reelStates[0] == 2) && (param0->reelStates[1] == 2) && (param0->reelStates[2] == 2)) {
        param0->unk_00 = 6;
    }

    return 0;
}

static int ov101_021D1DB4(SlotMachine *param0)
{
    if ((ov101_021D2C04(param0, 0) == 1) || (ov101_021D2C04(param0, 1) == 1) || (ov101_021D2C04(param0, 2) == 1)) {
        return 0;
    }

    ov101_021D4FF8(param0);
    param0->unk_00 = 7;
    return 1;
}

static int ov101_021D1DEC(SlotMachine *param0)
{
    SlotSymbol v0 = SlotMachine_FindWinningLines(param0, param0->outcomeFlags, &param0->winningLines);

    param0->winningSymbol = v0;

    if (v0 == 6) {
        if (param0->outcomeFlags & (SLOT_OUTCOME_CLEFAIRY_REPLAY | SLOT_OUTCOME_CLEFAIRY_POKE_BALL | SLOT_OUTCOME_CLEFAIRY_PIKACHU | SLOT_OUTCOME_CLEFAIRY_MOON_STONE)) {
            param0->unk_00 = 16;
            return 1;
        }

        if (param0->outcomeFlags != 0) {
            param0->unk_00 = 10;
            return 1;
        }

        param0->unk_00 = 8;
        return 1;
    }

    if (param0->outcomeFlags & (SLOT_OUTCOME_CLEFAIRY_REPLAY | SLOT_OUTCOME_CLEFAIRY_POKE_BALL | SLOT_OUTCOME_CLEFAIRY_PIKACHU | SLOT_OUTCOME_CLEFAIRY_MOON_STONE)) {
        if (param0->outcomeFlags & SLOT_OUTCOME_CLEFAIRY_REPLAY) {
            param0->unk_00 = 21;
        } else {
            param0->unk_00 = 19;
        }

        return 1;
    }

    if (v0 == 2) {
        param0->unk_00 = 14;
        return 1;
    }

    param0->unk_00 = 12;
    return 1;
}

static int ov101_021D1E54(SlotMachine *param0)
{
    ov101_021D4FF8(param0);

    param0->stateTimer = 0;
    param0->unk_00 = 9;

    return 1;
}

static int ov101_021D1E68(SlotMachine *param0)
{
    param0->stateTimer += FX32_ONE;

    if (param0->stateTimer >= (FX32_ONE * 8)) {
        param0->stateTimer = 0;
        param0->unk_00 = 0;
    }

    return 0;
}

static int ov101_021D1E84(SlotMachine *param0)
{
    ov101_021D4FF8(param0);
    ov101_021D4798(param0, 2);
    param0->unk_00 = 11;

    return 0;
}

static int ov101_021D1E9C(SlotMachine *param0)
{
    if (ov101_021D47AC(param0) == 1) {
        ov101_021D4798(param0, 0);
        param0->unk_00 = 0;
        return 1;
    }

    return 0;
}

static int ov101_021D1EBC(SlotMachine *param0)
{
    param0->payout = SlotMachine_CalculatePayout(param0);
    param0->unk_458 += param0->payout;
    param0->stateTimer = 0;
    param0->unk_00 = 13;

    ov101_021D45F8(param0);
    ov101_021D4798(param0, 11);

    return 0;
}

static int ov101_021D1EEC(SlotMachine *param0)
{
    param0->stateTimer += FX32_ONE;

    if (param0->stateTimer == (FX32_ONE * 30)) {
        ov101_021D4798(param0, 2);
    } else if (param0->stateTimer > (FX32_ONE * 30)) {
        if ((ov101_021D460C(param0) == 1) && (ov101_021D47AC(param0) == 1)) {
            ov101_021D4798(param0, 0);
            param0->stateTimer = 0;
            param0->unk_00 = 0;
            return 1;
        }
    }

    return 0;
}

static int ov101_021D1F34(SlotMachine *param0)
{
    param0->payout = 0;
    param0->stateTimer = 0;
    param0->unk_00 = 15;

    ov101_021D45F8(param0);
    ov101_021D4798(param0, 11);

    return 0;
}

static int ov101_021D1F54(SlotMachine *param0)
{
    param0->stateTimer += FX32_ONE;

    if (param0->stateTimer == (FX32_ONE * 15)) {
        ov101_021D4798(param0, 2);
    } else if (param0->stateTimer > (FX32_ONE * 15)) {
        if ((ov101_021D460C(param0) == 1) && (ov101_021D47AC(param0) == 1)) {
            ov101_021D4798(param0, 0);
            param0->stateTimer = 0;
            param0->unk_00 = 3;
            return 1;
        }
    }

    return 0;
}

static int ov101_021D1FA0(SlotMachine *param0)
{
    ov101_021D4FF8(param0);
    SlotMachine_SelectClefairyProfile(param0);
    SlotMachine_SelectClefairyAnimation(param0);
    ov101_021D4798(param0, 11);

    param0->stateTimer = 0;
    param0->unk_00 = 17;

    return 0;
}

static int ov101_021D1FC8(SlotMachine *param0)
{
    param0->stateTimer += FX32_ONE;

    if (param0->stateTimer >= (FX32_ONE * 8)) {
        ov101_021D4798(param0, 3);
        ov101_021D1894(param0, UnkEnum_ov101_021D1894_01);
        param0->unk_00 = 18;
    }

    return 0;
}

static int ov101_021D1FF4(SlotMachine *param0)
{
    if (ov101_021D47AC(param0) == 1) {
        param0->unk_00 = 23;
        return 1;
    }

    return 0;
}

static int ov101_021D200C(SlotMachine *param0)
{
    param0->payout = SlotMachine_CalculatePayout(param0);
    param0->stateTimer = 0;
    param0->unk_00 = 20;

    ov101_021D45F8(param0);
    SlotMachine_SelectClefairyProfile(param0);
    SlotMachine_SelectClefairyAnimation(param0);
    ov101_021D4798(param0, 11);

    return 0;
}

static int ov101_021D203C(SlotMachine *param0)
{
    param0->stateTimer += FX32_ONE;

    if (param0->stateTimer == (FX32_ONE * 30)) {
        ov101_021D1894(param0, UnkEnum_ov101_021D1894_01);
        ov101_021D4798(param0, 3);
    } else if (param0->stateTimer >= (FX32_ONE * 30)) {
        if ((ov101_021D460C(param0) == 1) && (ov101_021D47AC(param0) == 1)) {
            param0->stateTimer = 0;
            param0->unk_00 = 23;
            return 1;
        }
    }

    return 0;
}

static int ov101_021D2088(SlotMachine *param0)
{
    param0->stateTimer = 0;
    param0->unk_00 = 22;

    ov101_021D45F8(param0);
    ov101_021D4798(param0, 11);
    SlotMachine_SelectClefairyProfile(param0);
    SlotMachine_SelectClefairyAnimation(param0);

    return 0;
}

static int ov101_021D20B0(SlotMachine *param0)
{
    param0->stateTimer += FX32_ONE;

    if (param0->stateTimer == (FX32_ONE * 8)) {
        ov101_021D4798(param0, 3);
        ov101_021D1894(param0, UnkEnum_ov101_021D1894_01);
    } else if (param0->stateTimer >= (FX32_ONE * 8)) {
        if ((ov101_021D460C(param0) == 1) && (ov101_021D47AC(param0) == 1)) {
            param0->stateTimer = 0;
            param0->unk_00 = 24;
            return 1;
        }
    }

    return 0;
}

static int ov101_021D20FC(SlotMachine *param0)
{
    GF_ASSERT(param0->clefairyProfile < CLEFAIRY_PROFILE_COUNT);
    param0->unk_00 = 25;
    return 1;
}

static int ov101_021D2114(SlotMachine *param0)
{
    GF_ASSERT(param0->clefairyProfile < CLEFAIRY_PROFILE_COUNT);
    param0->unk_00 = 28;

    return 1;
}

static int ov101_021D212C(SlotMachine *param0)
{
    param0->payout = 0;
    param0->unk_68 = 0;
    param0->unk_00 = 26;
    param0->outcomeFlags = 0;

    ov101_021D5938(param0, 0);
    ov101_021D5938(param0, 1);
    ov101_021D5938(param0, 2);
    ov101_021D4FF8(param0);
    ov101_021D5200(param0);
    ov101_021D4798(param0, 7);

    if (param0->coins == 0) {
        param0->unk_00 = 60;
        param0->unk_04 = 63;
    } else if (param0->coins < 3) {
        param0->unk_00 = 59;
        param0->unk_04 = 63;
    } else if (param0->coins >= 50000) {
        param0->unk_00 = 61;
        param0->unk_04 = 26;
    }

    return 1;
}

static int ov101_021D2198(SlotMachine *param0)
{
    if (ov101_021D55F8(PAD_BUTTON_START) != 0) {
        param0->unk_00 = 63;
        ov101_021D5244(param0);
        return 0;
    }

    if (ov101_021D55F8(PAD_BUTTON_X) != 0) {
        param0->coins -= 3;
        param0->unk_45C += 3;
        param0->unk_00 = 27;

        Sound_PlayEffect(SEQ_SE_DP_ZUKAN02);
        ov101_021D5244(param0);
        ov101_021D5010(param0);

        return 0;
    }

    return 0;
}

static int ov101_021D21F4(SlotMachine *param0)
{
    if (ov101_021D55F8(PAD_BUTTON_START) != 0) {
        param0->coins += 3;
        param0->unk_00 = 63;
        return 0;
    }

    if (ov101_021D55F8(PAD_KEY_DOWN | PAD_BUTTON_X) != 0) {
        param0->unk_00 = 28;
        return 1;
    }

    return 0;
}

static int ov101_021D2228(SlotMachine *param0)
{
    SlotMachine_SelectClefairySpinOutcome(param0);

    param0->unk_460++;
    param0->unk_468++;
    param0->fullReelSlipEnabled = 0;

    if (param0->outcomeFlags & (SLOT_OUTCOME_REPLAY | SLOT_OUTCOME_CLEFAIRY_REPLAY | SLOT_OUTCOME_PIKACHU | SLOT_OUTCOME_CLEFAIRY_PIKACHU)) {
        param0->fullReelSlipEnabled = 1;
    }

    param0->unk_30 = 0;

    if (param0->outcomeFlags != 0) {
        param0->unk_30 = 1;
    }

    ov101_021D5938(param0, 0);
    ov101_021D5938(param0, 1);
    ov101_021D5938(param0, 2);
    ov101_021D5010(param0);

    ov101_021D2BDC(param0, 0);
    ov101_021D2BDC(param0, 1);
    ov101_021D2BDC(param0, 2);
    SlotMachine_ResetStopOrder(param0);

    ov101_021D4798(param0, 9);

    param0->reelStates[0] = 1;
    param0->reelStates[1] = 1;
    param0->reelStates[2] = 1;
    param0->stateTimer = 0;
    param0->unk_00 = 29;

    Sound_PlayEffect(SEQ_SE_DP_OPEN2);

    return 1;
}

static int ov101_021D22D0(SlotMachine *param0)
{
    param0->stateTimer += FX32_ONE;

    if (param0->stateTimer >= (FX32_ONE * 8)) {
        param0->stateTimer = 0;
        param0->unk_00 = 30;

        return 1;
    }

    return 0;
}

static int ov101_021D22F0(SlotMachine *param0)
{
    u32 v0 = gSystem.pressedKeys;

    if ((param0->reelStates[0] == 1) && (v0 & PAD_BUTTON_Y)) {
        param0->reelStates[0] = 2;

        SlotMachine_RecordStopButton(param0, PAD_BUTTON_Y);

        if (SlotMachine_StoppedLeftToRight(param0) == 0) {
            param0->fullReelSlipEnabled = 0;
        }

        ov101_021D58F4(param0, 0);
        ov101_021D2BF4(param0, 0);
        Sound_PlayEffect(SEQ_SE_DP_UG_022);
    } else if ((param0->reelStates[1] == 1) && (v0 & PAD_BUTTON_B)) {
        param0->reelStates[1] = 2;
        SlotMachine_RecordStopButton(param0, PAD_BUTTON_B);

        if (SlotMachine_StoppedLeftToRight(param0) == 0) {
            param0->fullReelSlipEnabled = 0;
        }

        ov101_021D58F4(param0, 1);
        ov101_021D2BF4(param0, 1);
        Sound_PlayEffect(SEQ_SE_DP_UG_022);
    } else if ((param0->reelStates[2] == 1) && (v0 & PAD_BUTTON_A)) {
        param0->reelStates[2] = 2;
        SlotMachine_RecordStopButton(param0, PAD_BUTTON_A);

        if (SlotMachine_StoppedLeftToRight(param0) == 0) {
            param0->fullReelSlipEnabled = 0;
        }

        ov101_021D58F4(param0, 2);
        ov101_021D2BF4(param0, 2);
        Sound_PlayEffect(SEQ_SE_DP_UG_022);
    }

    if ((param0->reelStates[0] == 2) && (param0->reelStates[1] == 2) && (param0->reelStates[2] == 2)) {
        param0->unk_00 = 31;
    }

    return 0;
}

static int ov101_021D23E8(SlotMachine *param0)
{
    if ((ov101_021D2C04(param0, 0) == 1) || (ov101_021D2C04(param0, 1) == 1) || (ov101_021D2C04(param0, 2) == 1)) {
        return 0;
    }

    ov101_021D4FF8(param0);
    param0->unk_00 = 32;
    return 1;
}

static int ov101_021D2420(SlotMachine *param0)
{
    SlotSymbol v0 = SlotMachine_FindWinningLines(param0, param0->outcomeFlags, &param0->winningLines);

    param0->winningSymbol = v0;

    if (v0 == 6) {
        param0->unk_00 = 33;
        return 1;
    }

    if (param0->outcomeFlags & (SLOT_OUTCOME_GALACTIC | SLOT_OUTCOME_SEVEN)) {
        param0->unk_00 = 39;
        return 1;
    }

    if (v0 == 2) {
        param0->unk_00 = 37;
        return 1;
    }

    param0->unk_00 = 35;
    return 1;
}

static int ov101_021D2464(SlotMachine *param0)
{
    ov101_021D4FF8(param0);
    ov101_021D4798(param0, 7);

    param0->stateTimer = 0;
    param0->unk_00 = 34;

    return 1;
}

static int ov101_021D2480(SlotMachine *param0)
{
    param0->stateTimer += FX32_ONE;

    if (param0->stateTimer >= (FX32_ONE * 8)) {
        param0->stateTimer = 0;
        param0->unk_00 = 25;

        return 1;
    }

    return 0;
}

static int ov101_021D24A0(SlotMachine *param0)
{
    param0->payout = SlotMachine_CalculatePayout(param0);
    param0->unk_458 += param0->payout;
    param0->stateTimer = 0;
    param0->unk_00 = 36;

    ov101_021D45F8(param0);
    ov101_021D4798(param0, 10);

    return 0;
}

static int ov101_021D24D0(SlotMachine *param0)
{
    if (ov101_021D460C(param0) == 1) {
        ov101_021D4798(param0, 7);
        param0->unk_00 = 25;
        return 1;
    }

    return 0;
}

static int ov101_021D24F0(SlotMachine *param0)
{
    param0->payout = 0;
    param0->stateTimer = 0;
    param0->unk_00 = 38;

    ov101_021D45F8(param0);
    ov101_021D4798(param0, 10);

    return 0;
}

static int ov101_021D2510(SlotMachine *param0)
{
    param0->stateTimer += FX32_ONE;

    if (param0->stateTimer > (FX32_ONE * 15)) {
        if (ov101_021D460C(param0) == 1) {
            ov101_021D4798(param0, 7);
            ov101_021D4FF8(param0);

            param0->stateTimer = 0;
            param0->unk_00 = 28;

            return 1;
        }
    }

    return 0;
}

static int ov101_021D254C(SlotMachine *param0)
{
    param0->payout = SlotMachine_CalculatePayout(param0);
    param0->unk_458 += param0->payout;
    param0->stateTimer = 0;
    param0->unk_00 = 40;

    ov101_021D45F8(param0);
    ov101_021D4798(param0, 10);
    ov101_021D53B0(param0);
    ov101_021D1894(param0, UnkEnum_ov101_021D1894_02);

    param0->unk_454 = ov101_021D7B08(param0);

    return 0;
}

static int ov101_021D2598(SlotMachine *param0)
{
    if (ov101_021D460C(param0) == 1) {
        OverworldAnimManager_Finish(param0->unk_454);
        ov101_021D4798(param0, 7);
        param0->unk_00 = 41;
        return 1;
    }

    return 0;
}

static int ov101_021D25C4(SlotMachine *param0)
{
    ov101_021D47B4(param0);

    param0->unk_1C = 0;
    param0->unk_14 = 0;
    param0->unk_08 = 1;
    param0->unk_00 = 42;

    return 1;
}

static int ov101_021D25DC(SlotMachine *param0)
{
    param0->unk_0C++;
    param0->unk_1C++;

    if (param0->unk_1C > 999) {
        param0->unk_1C = 999;
    }

    ov101_021D79BC(param0, param0->unk_1C);

    param0->unk_10 = 15 + 1;
    param0->unk_08 = 1;
    param0->unk_24 = 0;
    param0->unk_28 = 0;
    param0->unk_2C = 0;

    if (SlotMachine_RollBonusContinuation(param0) == 0) {
        param0->unk_2C = 1;
    }

    param0->unk_00 = 43;
    return 1;
}

static int ov101_021D2628(SlotMachine *param0)
{
    param0->unk_10--;
    GF_ASSERT((int)param0->unk_10 >= 1);

    ov101_021D5938(param0, 0);
    ov101_021D5938(param0, 1);
    ov101_021D5938(param0, 2);
    ov101_021D4FF8(param0);
    ov101_021D5200(param0);
    ov101_021D4798(param0, 7);

    param0->unk_00 = 44;

    if (param0->coins == 0) {
        param0->unk_00 = 60;
        param0->unk_04 = 63;
    } else if (param0->coins < 1) {
        param0->unk_00 = 60;
        param0->unk_04 = 63;
    } else if (param0->coins >= 50000) {
        param0->unk_00 = 61;
        param0->unk_04 = 44;
    }

    return 1;
}

static int ov101_021D269C(SlotMachine *param0)
{
    if (ov101_021D55F8(PAD_BUTTON_START) != 0) {
        param0->unk_00 = 63;
        return 0;
    }

    if (ov101_021D55F8(PAD_BUTTON_X) != 0) {
        param0->coins -= 1;
        param0->unk_14 -= 1;
        param0->unk_45C += 1;

        if ((int)param0->unk_14 < 0) {
            param0->unk_14 = 0;
        }

        param0->unk_00 = 45;

        Sound_PlayEffect(SEQ_SE_DP_ZUKAN02);
        ov101_021D5244(param0);
        ov101_021D4FB8(param0, UnkEnum_ov101_021D4F58_00);

        return 0;
    }

    return 0;
}

static int ov101_021D2704(SlotMachine *param0)
{
    if (ov101_021D55F8(PAD_BUTTON_START) != 0) {
        param0->coins += 1;
        param0->unk_00 = 63;
        return 0;
    }

    if (ov101_021D55F8(PAD_KEY_DOWN | PAD_BUTTON_X) != 0) {
        param0->unk_00 = 46;
        return 1;
    }

    return 0;
}

static int ov101_021D2738(SlotMachine *param0)
{
    param0->unk_460++;
    param0->unk_46C++;
    param0->outcomeFlags = SLOT_OUTCOME_REPLAY;
    param0->unk_30 = 1;
    param0->fullReelSlipEnabled = 1;

    ov101_021D5938(param0, 0);
    ov101_021D5938(param0, 1);
    ov101_021D5938(param0, 2);
    ov101_021D4FB8(param0, UnkEnum_ov101_021D4F58_00);

    ov101_021D2BDC(param0, 0);
    ov101_021D2BDC(param0, 1);
    ov101_021D2BDC(param0, 2);
    SlotMachine_ResetStopOrder(param0);
    SlotMachine_ChooseBonusStopOrder(param0);

    param0->reelStates[0] = 1;
    param0->reelStates[1] = 1;
    param0->reelStates[2] = 1;
    param0->stateTimer = 0;
    param0->unk_00 = 47;

    Sound_PlayEffect(SEQ_SE_DP_OPEN2);

    if ((param0->unk_24 == 0) && (param0->unk_28 == 0)) {
        if (SlotMachine_RollRedMoon(param0) == 1) {
            param0->unk_28 = 1;
            param0->unk_4C0++;
        }

        if (param0->unk_28 == 1) {
            ov101_021D53F8(param0, 1);
        }
    }

    if ((param0->unk_24 == 0) && (param0->unk_28 == 0)) {
        if (SlotMachine_RollWhiteMoon(param0) == 1) {
            param0->unk_24 = 1;
            param0->unk_4BC++;
        }

        if (param0->unk_24 == 1) {
            ov101_021D53F8(param0, 0);
        }
    }

    return 1;
}

static int ov101_021D2828(SlotMachine *param0)
{
    param0->stateTimer += FX32_ONE;

    if (param0->stateTimer >= (FX32_ONE * 8)) {
        param0->stateTimer = 0;
        param0->unk_00 = 48;
        ov101_021D4798(param0, 6);
        return 1;
    }

    return 0;
}

static int ov101_021D2850(SlotMachine *param0)
{
    u32 v0 = gSystem.pressedKeys;

    if ((param0->reelStates[0] == 1) && (v0 & PAD_BUTTON_Y)) {
        param0->reelStates[0] = 2;
        SlotMachine_RecordStopButton(param0, PAD_BUTTON_Y);

        if (SlotMachine_FollowedClefairyOrder(param0) == 0) {
            param0->fullReelSlipEnabled = 0;
            param0->unk_30 = 0;
        }

        ov101_021D58F4(param0, 0);
        ov101_021D2BF4(param0, 0);
        Sound_PlayEffect(SEQ_SE_DP_SELECT_SLOT);
    } else if ((param0->reelStates[1] == 1) && (v0 & PAD_BUTTON_B)) {
        param0->reelStates[1] = 2;
        SlotMachine_RecordStopButton(param0, PAD_BUTTON_B);

        if (SlotMachine_FollowedClefairyOrder(param0) == 0) {
            param0->fullReelSlipEnabled = 0;
            param0->unk_30 = 0;
        }

        ov101_021D58F4(param0, 1);
        ov101_021D2BF4(param0, 1);
        Sound_PlayEffect(SEQ_SE_DP_SELECT_SLOT);
    } else if ((param0->reelStates[2] == 1) && (v0 & PAD_BUTTON_A)) {
        param0->reelStates[2] = 2;
        SlotMachine_RecordStopButton(param0, PAD_BUTTON_A);

        if (SlotMachine_FollowedClefairyOrder(param0) == 0) {
            param0->fullReelSlipEnabled = 0;
            param0->unk_30 = 0;
        }

        ov101_021D58F4(param0, 2);
        ov101_021D2BF4(param0, 2);
        Sound_PlayEffect(SEQ_SE_DP_SELECT_SLOT);
    }

    if ((param0->reelStates[0] == 2) && (param0->reelStates[1] == 2) && (param0->reelStates[2] == 2)) {
        param0->unk_00 = 49;
    }

    return 0;
}

static int ov101_021D2950(SlotMachine *param0)
{
    if ((ov101_021D2C04(param0, 0) == 1) || (ov101_021D2C04(param0, 1) == 1) || (ov101_021D2C04(param0, 2) == 1)) {
        return 0;
    }

    ov101_021D4FF8(param0);
    param0->unk_00 = 50;
    return 1;
}

static int ov101_021D2988(SlotMachine *param0)
{
    SlotSymbol v0 = SlotMachine_FindBonusReplay(param0, param0->outcomeFlags, &param0->winningLines);

    param0->winningSymbol = v0;

    if (v0 == 6) {
        if (param0->unk_28 == 1) {
            param0->unk_28 = 3;
        }

        param0->unk_00 = 51;
        return 1;
    }

    if (param0->unk_28 == 1) {
        param0->unk_28 = 2;
    }

    param0->unk_00 = 52;

    return 1;
}

static int ov101_021D29C0(SlotMachine *param0)
{
    ov101_021D4FF8(param0);
    ov101_021D4798(param0, 7);

    if ((int)param0->unk_10 <= 1) {
        param0->unk_00 = 54;
    } else {
        param0->unk_00 = 43;
    }

    return 0;
}

static int ov101_021D29E4(SlotMachine *param0)
{
    param0->payout = sBonusPayouts[param0->winningSymbol];
    param0->unk_458 += param0->payout;

    ov101_021D45F8(param0);
    ov101_021D4798(param0, 10);

    param0->stateTimer = 0;
    param0->unk_00 = 53;

    return 0;
}

static int ov101_021D2A18(SlotMachine *param0)
{
    if (ov101_021D460C(param0) == 0) {
        return 0;
    }

    ov101_021D4798(param0, 7);

    if ((int)param0->unk_10 <= 1) {
        param0->unk_00 = 54;
    } else {
        param0->unk_00 = 43;
    }

    return 1;
}

static int ov101_021D2A44(SlotMachine *param0)
{
    param0->unk_10--;
    GF_ASSERT(param0->unk_10 == 0);

    if ((param0->unk_2C == 1) && (param0->unk_24 == 0)) {
        ov101_021D4798(param0, 8);
        param0->unk_00 = 58;
        return 0;
    }

    param0->unk_00 = 55;
    return 1;
}

static int ov101_021D2A78(SlotMachine *param0)
{
    BonusTransition v0;

    SlotMachine_ApplyRepeatChanceDecay(param0);
    v0 = SlotMachine_SelectBonusTransition(param0);

    if (param0->unk_24 == 1) {
        v0 = BONUS_TRANSITION_STANDARD;
    }

    if (v0 == BONUS_TRANSITION_STANDARD) {
        ov101_021D4798(param0, 5);
        param0->unk_00 = 56;
        return 0;
    }

    if (v0 == BONUS_TRANSITION_SPECIAL) {
        ov101_021D4798(param0, 12);
        param0->unk_00 = 57;
        return 0;
    }

    Sound_PlayPokemonCry(SPECIES_CLEFAIRY, 0);
    param0->unk_00 = 42;
    return 0;
}

static int ov101_021D2AC8(SlotMachine *param0)
{
    if (ov101_021D47AC(param0) == 0) {
        return 0;
    }

    param0->unk_00 = 42;
    return 1;
}

static int ov101_021D2AE0(SlotMachine *param0)
{
    if (ov101_021D47AC(param0) == 0) {
        return 0;
    }

    param0->unk_00 = 42;
    return 1;
}

static int ov101_021D2AF8(SlotMachine *param0)
{
    if (ov101_021D47AC(param0) == 0) {
        return 0;
    }

    if (param0->unk_1C > param0->unk_20) {
        param0->unk_20 = param0->unk_1C;
    }

    ov101_021D1894(param0, UnkEnum_ov101_021D1894_00);
    ov101_021D53D4(param0);
    param0->unk_00 = 0;

    return 1;
}

static int ov101_021D2B28(SlotMachine *param0)
{
    ov101_021D148C(param0, 0);
    param0->unk_00 = 62;
    return 0;
}

static int ov101_021D2B3C(SlotMachine *param0)
{
    ov101_021D148C(param0, 2);
    param0->unk_00 = 62;
    return 0;
}

static int ov101_021D2B50(SlotMachine *param0)
{
    ov101_021D148C(param0, 1);
    param0->unk_00 = 62;
    return 0;
}

static int ov101_021D2B64(SlotMachine *param0)
{
    if (ov101_021D55F8(PAD_BUTTON_A | PAD_BUTTON_B)) {
        ov101_021D14E4(param0);
        param0->unk_00 = param0->unk_04;
    }

    return 0;
}

static int ov101_021D2B80(SlotMachine *param0)
{
    ov101_021D5244(param0);
    return 2;
}

static int (*const Unk_ov101_021D8838[64])(SlotMachine *) = {
    ov101_021D1AD0,
    ov101_021D1B40,
    ov101_021D1B9C,
    ov101_021D1BD0,
    ov101_021D1C9C,
    ov101_021D1CBC,
    ov101_021D1DB4,
    ov101_021D1DEC,
    ov101_021D1E54,
    ov101_021D1E68,
    ov101_021D1E84,
    ov101_021D1E9C,
    ov101_021D1EBC,
    ov101_021D1EEC,
    ov101_021D1F34,
    ov101_021D1F54,
    ov101_021D1FA0,
    ov101_021D1FC8,
    ov101_021D1FF4,
    ov101_021D200C,
    ov101_021D203C,
    ov101_021D2088,
    ov101_021D20B0,
    ov101_021D20FC,
    ov101_021D2114,
    ov101_021D212C,
    ov101_021D2198,
    ov101_021D21F4,
    ov101_021D2228,
    ov101_021D22D0,
    ov101_021D22F0,
    ov101_021D23E8,
    ov101_021D2420,
    ov101_021D2464,
    ov101_021D2480,
    ov101_021D24A0,
    ov101_021D24D0,
    ov101_021D24F0,
    ov101_021D2510,
    ov101_021D254C,
    ov101_021D2598,
    ov101_021D25C4,
    ov101_021D25DC,
    ov101_021D2628,
    ov101_021D269C,
    ov101_021D2704,
    ov101_021D2738,
    ov101_021D2828,
    ov101_021D2850,
    ov101_021D2950,
    ov101_021D2988,
    ov101_021D29C0,
    ov101_021D29E4,
    ov101_021D2A18,
    ov101_021D2A44,
    ov101_021D2A78,
    ov101_021D2AC8,
    ov101_021D2AE0,
    ov101_021D2AF8,
    ov101_021D2B28,
    ov101_021D2B3C,
    ov101_021D2B50,
    ov101_021D2B64,
    ov101_021D2B80
};

static void ov101_021D2B8C(SlotMachine *param0)
{
    u32 v0 = 0;
    SlotReelController *v1 = param0->reelControllers;

    do {
        v1->unk_00 = 0;
        v1->unk_10 = v0;
        v1->unk_20 = param0;
        v1->unk_1C = SysTask_Start(ov101_021D2C10, &param0->reelControllers[v0], 129 + v0);
        v1++;
        v0++;
    } while (v0 < 3);
}

static void ov101_021D2BC0(SlotMachine *param0)
{
    u32 v0 = 0;

    do {
        SysTask_Done(param0->reelControllers[v0].unk_1C);
        v0++;
    } while (v0 < 3);
}

static void ov101_021D2BDC(SlotMachine *param0, SlotReel param1)
{
    param0->reelControllers[param1].unk_00 = 1;
    param0->reelControllers[param1].unk_04 = 1;
}

static void ov101_021D2BF4(SlotMachine *param0, SlotReel param1)
{
    param0->reelControllers[param1].unk_00 = 2;
}

static int ov101_021D2C04(SlotMachine *param0, SlotReel param1)
{
    return param0->reelControllers[param1].unk_04;
}

static void ov101_021D2C10(SysTask *param0, void *param1)
{
    SlotReelController *v0 = param1;
    SlotMachine *v1 = v0->unk_20;

    while (Unk_ov101_021D86C4[v0->unk_00](v0, v1) == 1) {
        (void)0;
    }
}

static int ov101_021D2C30(SlotReelController *param0, SlotMachine *param1)
{
    return 0;
}

static int ov101_021D2C34(SlotReelController *param0, SlotMachine *param1)
{
    SlotMachine_AdvanceReel(param1, param0->unk_10, param1->reelSpeed);
    return 0;
}

static int ov101_021D2C4C(SlotReelController *param0, SlotMachine *param1)
{
    param0->unk_00++;
    param0->unk_14 = 0;
    param0->unk_18 = 0;

    if (param1->unk_30 == 1) {
        if (param1->unk_08 == 0) {
            if (ov101_021D2D88(param0, param1) == 0) {
                ov101_021D3780(param0, param1);
                param1->unk_30 = 0;
            }
        } else {
            if (ov101_021D2DC0(param0, param1) == 0) {
                ov101_021D3830(param0, param1);
                param1->unk_30 = 0;
            }
        }
    } else {
        if (param1->unk_08 == 0) {
            ov101_021D3780(param0, param1);
        } else {
            ov101_021D3830(param0, param1);
        }
    }

    return 1;
}

static int ov101_021D2CA8(SlotReelController *param0, SlotMachine *param1)
{
    fx32 v0, v1;
    int v2 = param0->unk_10;
    int v3 = 0;

    v0 = param1->reelPositions[v2] % (FX32_ONE * 32);

    if (v0) {
        v3 = 1;
        v1 = param1->reelSpeed;

        if (v0 < v1) {
            v1 = v0;
        }

        v0 = SlotMachine_AdvanceReelToBoundary(param1, v2, v1);
    } else if (param0->unk_18) {
        v3 = 1;
        param0->unk_18--;
        SlotMachine_AdvanceReel(param1, v2, param1->reelSpeed);
        v0 = param1->reelPositions[v2] % (FX32_ONE * 32);
    }

    if ((v0 == 0) && (param0->unk_18 == 0)) {
        fx32 v4[5] = { (FX32_ONE * 4), (FX32_ONE * 8), (FX32_ONE * 8), (FX32_ONE * 8), (FX32_ONE * 16) };
        s32 v5 = param0->unk_18;

        if (v5 > 4) {
            v5 = 4;
        }

        param0->unk_08 = v4[v5];
        param0->unk_0C = 0;
        param0->unk_00++;

        if (v3 == 0) {
            return 1;
        }
    }

    return 0;
}

static int ov101_021D2D50(SlotReelController *param0, SlotMachine *param1)
{
    int v0 = param0->unk_10;

    param1->reelBounceOffsets[v0] = param0->unk_08;
    param0->unk_08 = -param0->unk_08;
    param0->unk_0C++;

    if ((param0->unk_0C & 0x1) == 0) {
        param0->unk_08 >>= 2;
    }

    if (param0->unk_08 == 0) {
        param0->unk_00 = 0;
        param0->unk_04 = 0;
        param1->reelBounceOffsets[v0] = 0;
    }

    return 0;
}

static int (*const Unk_ov101_021D86C4[5])(SlotReelController *, SlotMachine *) = {
    ov101_021D2C30,
    ov101_021D2C34,
    ov101_021D2C4C,
    ov101_021D2CA8,
    ov101_021D2D50,
};

static int ov101_021D2D88(SlotReelController *param0, SlotMachine *param1)
{
    if (param1->outcomeFlags == 0) {
        return 0;
    }

    switch (param0->unk_10) {
    case 0:
        return ov101_021D2DE0(param0, param1);
    case 1:
        return ov101_021D2E1C(param0, param1);
    case 2:
        return ov101_021D2E58(param0, param1);
    }

    GF_ASSERT(FALSE);
    return 0;
}

static int ov101_021D2DC0(SlotReelController *param0, SlotMachine *param1)
{
    if (param1->outcomeFlags == 0) {
        return 0;
    }

    {
        SlotSymbol v0 = SlotMachine_GetSelectedSymbol(param1->outcomeFlags);
        return ov101_021D3738(param0, param1, v0);
    }
}

static int ov101_021D2DE0(SlotReelController *param0, SlotMachine *param1)
{
    SlotSymbol v0 = SlotMachine_GetSelectedSymbol(param1->outcomeFlags);

    if (v0 == 6) {
        return 0;
    }

    if (ov101_021D38FC(param0, param1) == 1) {
        return ov101_021D2E94(param0, param1, v0);
    }

    return ov101_021D2FAC(param0, param1, v0);
}

static int ov101_021D2E1C(SlotReelController *param0, SlotMachine *param1)
{
    SlotSymbol v0 = SlotMachine_GetSelectedSymbol(param1->outcomeFlags);

    if (v0 == 6) {
        return 0;
    }

    if (ov101_021D38FC(param0, param1) == 1) {
        return ov101_021D32EC(param0, param1, v0);
    }

    return ov101_021D3394(param0, param1, v0);
}

static int ov101_021D2E58(SlotReelController *param0, SlotMachine *param1)
{
    SlotSymbol v0 = SlotMachine_GetSelectedSymbol(param1->outcomeFlags);

    if (v0 == 6) {
        return 0;
    }

    if (ov101_021D38FC(param0, param1) == 1) {
        return ov101_021D32EC(param0, param1, v0);
    }

    return ov101_021D3394(param0, param1, v0);
}

static int ov101_021D2E94(SlotReelController *param0, SlotMachine *param1, SlotSymbol param2)
{
    int v0, v1, v2, v3, v4;
    int v5 = param0->unk_10;

    for (v0 = 1; v0 <= 3; v0++) {
        if (SlotMachine_GetVisibleReelSymbol(param1, v5, v0) == param2) {
            for (v1 = 0; (v0 + v1) <= 3; v1++) {
                if (ov101_021D3B34(param1, v1, param2) == 1) {
                    param0->unk_14 = v0 + v1;
                    param0->unk_18 = v1;
                    return 1;
                }
            }
        }
    }

    v2 = 4;

    if (param1->fullReelSlipEnabled == 1) {
        v2 = 21;
    }

    v4 = (int)param1->reelSymbolIndices[0];

    for (v0 = 1; v0 <= v2; v0++) {
        if (SlotMachine_GetVisibleReelSymbol(param1, v5, 1 - v0) == param2) {
            for (v1 = 0; v1 < 3; v1++) {
                if (ov101_021D3B34(param1, v0 + v1, param2) == 1) {
                    if (v1 == 0) {
                        v3 = v4 % 4;

                        if ((v3 == 0) && (ov101_021D3B34(param1, v0 + 2, param2) == 1)) {
                            param0->unk_14 = 3;
                            param0->unk_18 = v0 + 2;
                            return 1;
                        }
                    } else if (v1 == 1) {
                        v3 = v4 % 6;

                        if ((v3 < 2) && (ov101_021D3B34(param1, v0 + 2, param2) == 1)) {
                            param0->unk_14 = 3;
                            param0->unk_18 = v0 + 2;
                            return 1;
                        }
                    }

                    param0->unk_14 = 1 + v1;
                    param0->unk_18 = v0 + v1;
                    return 1;
                }
            }
        }
    }

    return 0;
}

static int ov101_021D2FAC(SlotReelController *param0, SlotMachine *param1, SlotSymbol param2)
{
    int v0, v1, v2, v3, v4, v5;
    int v6 = param0->unk_10;

    if (ov101_021D394C(param0, param1, &v2, &v3, &v4) == 0) {
        return 0;
    }

    if (ov101_021D3B34(param1, 0, param2) == 1) {
        if (SlotMachine_GetVisibleReelSymbol(param1, v6, v2) == param2) {
            param0->unk_14 = v2;
            param0->unk_18 = 0;
            return 1;
        }

        if ((v3 != 0) && (SlotMachine_GetVisibleReelSymbol(param1, v6, v3) == param2)) {
            param0->unk_14 = v3;
            param0->unk_18 = 0;
            return 1;
        }

        if ((v4 != 0) && (SlotMachine_GetVisibleReelSymbol(param1, v6, v4) == param2)) {
            param0->unk_14 = v4;
            param0->unk_18 = 0;
            return 1;
        }
    }

    v5 = 4;

    if (param1->fullReelSlipEnabled == 1) {
        v5 = 21;
    }

    if (v3 == 0) {
        for (v0 = 1; v0 <= v5; v0++) {
            if (SlotMachine_GetVisibleReelSymbol(param1, v6, v2 - v0) == param2) {
                if (ov101_021D3B34(param1, v0, param2) == 1) {
                    param0->unk_14 = v2;
                    param0->unk_18 = v0;
                    return 1;
                }
            }
        }

        return 0;
    }

    if (v4 == 0) {
        for (v0 = 1; v0 <= v5; v0++) {
            if (v0 & 0x1) {
                if (SlotMachine_GetVisibleReelSymbol(param1, v6, v2 - v0) == param2) {
                    if (ov101_021D3B34(param1, v0, param2) == 1) {
                        param0->unk_14 = v2;
                        param0->unk_18 = v0;
                        return 1;
                    }
                }

                if (SlotMachine_GetVisibleReelSymbol(param1, v6, v3 - v0) == param2) {
                    if (ov101_021D3B34(param1, v0, param2) == 1) {
                        param0->unk_14 = v3;
                        param0->unk_18 = v0;
                        return 1;
                    }
                }
            } else {
                if (SlotMachine_GetVisibleReelSymbol(param1, v6, v3 - v0) == param2) {
                    if (ov101_021D3B34(param1, v0, param2) == 1) {
                        param0->unk_14 = v3;
                        param0->unk_18 = v0;
                        return 1;
                    }
                }

                if (SlotMachine_GetVisibleReelSymbol(param1, v6, v2 - v0) == param2) {
                    if (ov101_021D3B34(param1, v0, param2) == 1) {
                        param0->unk_14 = v2;
                        param0->unk_18 = v0;
                        return 1;
                    }
                }
            }
        }

        return 0;
    }

    for (v0 = 1; v0 <= v5; v0++) {
        int v7 = v0 & 0x3;

        if (v7 == 0) {
            if (SlotMachine_GetVisibleReelSymbol(param1, v6, v2 - v0) == param2) {
                if (ov101_021D3B34(param1, v0, param2) == 1) {
                    param0->unk_14 = v2;
                    param0->unk_18 = v0;
                    return 1;
                }
            }

            if (SlotMachine_GetVisibleReelSymbol(param1, v6, v3 - v0) == param2) {
                if (ov101_021D3B34(param1, v0, param2) == 1) {
                    param0->unk_14 = v3;
                    param0->unk_18 = v0;
                    return 1;
                }
            }

            if (SlotMachine_GetVisibleReelSymbol(param1, v6, v4 - v0) == param2) {
                if (ov101_021D3B34(param1, v0, param2) == 1) {
                    param0->unk_14 = v4;
                    param0->unk_18 = v0;
                    return 1;
                }
            }
        } else if (v7 == 1) {
            if (SlotMachine_GetVisibleReelSymbol(param1, v6, v3 - v0) == param2) {
                if (ov101_021D3B34(param1, v0, param2) == 1) {
                    param0->unk_14 = v3;
                    param0->unk_18 = v0;
                    return 1;
                }
            }

            if (SlotMachine_GetVisibleReelSymbol(param1, v6, v2 - v0) == param2) {
                if (ov101_021D3B34(param1, v0, param2) == 1) {
                    param0->unk_14 = v2;
                    param0->unk_18 = v0;
                    return 1;
                }
            }
        } else {
            if (SlotMachine_GetVisibleReelSymbol(param1, v6, v4 - v0) == param2) {
                if (ov101_021D3B34(param1, v0, param2) == 1) {
                    param0->unk_14 = v4;
                    param0->unk_18 = v0;
                    return 1;
                }
            }

            if (SlotMachine_GetVisibleReelSymbol(param1, v6, v2 - v0) == param2) {
                if (ov101_021D3B34(param1, v0, param2) == 1) {
                    param0->unk_14 = v2;
                    param0->unk_18 = v0;
                    return 1;
                }
            }

            if (SlotMachine_GetVisibleReelSymbol(param1, v6, v3 - v0) == param2) {
                if (ov101_021D3B34(param1, v0, param2) == 1) {
                    param0->unk_14 = v3;
                    param0->unk_18 = v0;
                    return 1;
                }
            }
        }
    }

    return 0;
}

static int ov101_021D32EC(SlotReelController *param0, SlotMachine *param1, SlotSymbol param2)
{
    int v0, v1, v2;
    int v3 = param0->unk_10;

    for (v0 = 1; v0 <= 3; v0++) {
        if (SlotMachine_GetVisibleReelSymbol(param1, v3, v0) == param2) {
            param0->unk_14 = v0;
            param0->unk_18 = 0;
            return 1;
        }
    }

    v2 = 4;

    if (param1->fullReelSlipEnabled == 1) {
        v2 = 21;
    }

    for (v0 = 1; v0 <= v2; v0++) {
        if (SlotMachine_GetVisibleReelSymbol(param1, v3, 1 - v0) == param2) {
            v1 = v0 % 4;

            if (v1 == 1) {
                param0->unk_14 = 3;
                param0->unk_18 = v0 + 2;
                return 1;
            }

            if ((v1 == 2) || (v1 == 3)) {
                param0->unk_14 = 2;
                param0->unk_18 = v0 + 1;
                return 1;
            }

            param0->unk_14 = 1;
            param0->unk_18 = v0;
            return 1;
        }
    }

    return 0;
}

static int ov101_021D3394(SlotReelController *param0, SlotMachine *param1, SlotSymbol param2)
{
    int v0, v1, v2, v3, v4, v5, v6 = 4, v7 = param0->unk_10;

    if (ov101_021D394C(param0, param1, &v3, &v4, &v5) == 0) {
        return 0;
    }

    if (SlotMachine_GetVisibleReelSymbol(param1, v7, v3) == param2) {
        param0->unk_14 = v3;
        param0->unk_18 = 0;
        return 1;
    }

    if ((v4 != 0) && (SlotMachine_GetVisibleReelSymbol(param1, v7, v4) == param2)) {
        param0->unk_14 = v4;
        param0->unk_18 = 0;
        return 1;
    }

    if ((v5 != 0) && (SlotMachine_GetVisibleReelSymbol(param1, v7, v5) == param2)) {
        param0->unk_14 = v5;
        param0->unk_18 = 0;
        return 1;
    }

    v6 = 4;

    if (param1->fullReelSlipEnabled == 1) {
        v6 = 21;
    }

    if (v4 == 0) {
        for (v0 = 1; v0 <= v6; v0++) {
            if (SlotMachine_GetVisibleReelSymbol(param1, v7, v3 - v0) == param2) {
                param0->unk_14 = v3;
                param0->unk_18 = v0;
                return 1;
            }
        }

        return 0;
    }

    v2 = (int)param1->reelSymbolIndices[v7];

    if (v5 == 0) {
        if (v2 & 0x1) {
            for (v0 = 1; v0 <= v6; v0++) {
                if (SlotMachine_GetVisibleReelSymbol(param1, v7, v3 - v0) == param2) {
                    param0->unk_14 = v3;
                    param0->unk_18 = v0;
                    return 1;
                }
            }

            for (v0 = 1; v0 <= v6; v0++) {
                if (SlotMachine_GetVisibleReelSymbol(param1, v7, v4 - v0) == param2) {
                    param0->unk_14 = v4;
                    param0->unk_18 = v0;
                    return 1;
                }
            }
        } else {
            for (v0 = 1; v0 <= v6; v0++) {
                if (SlotMachine_GetVisibleReelSymbol(param1, v7, v4 - v0) == param2) {
                    param0->unk_14 = v4;
                    param0->unk_18 = v0;
                    return 1;
                }
            }

            for (v0 = 1; v0 <= v6; v0++) {
                if (SlotMachine_GetVisibleReelSymbol(param1, v7, v3 - v0) == param2) {
                    param0->unk_14 = v3;
                    param0->unk_18 = v0;
                    return 1;
                }
            }
        }

        return 0;
    }

    v2 %= 3;

    if (v2 == 0) {
        for (v0 = 1; v0 <= v6; v0++) {
            if (SlotMachine_GetVisibleReelSymbol(param1, v7, v3 - v0) == param2) {
                param0->unk_14 = v3;
                param0->unk_18 = v0;
                return 1;
            }
        }

        for (v0 = 1; v0 <= v6; v0++) {
            if (SlotMachine_GetVisibleReelSymbol(param1, v7, v4 - v0) == param2) {
                param0->unk_14 = v4;
                param0->unk_18 = v0;
                return 1;
            }
        }

        for (v0 = 1; v0 <= v6; v0++) {
            if (SlotMachine_GetVisibleReelSymbol(param1, v7, v5 - v0) == param2) {
                param0->unk_14 = v5;
                param0->unk_18 = v0;
                return 1;
            }
        }
    } else if (v2 == 1) {
        for (v0 = 1; v0 <= v6; v0++) {
            if (SlotMachine_GetVisibleReelSymbol(param1, v7, v4 - v0) == param2) {
                param0->unk_14 = v4;
                param0->unk_18 = v0;
                return 1;
            }
        }

        for (v0 = 1; v0 <= v6; v0++) {
            if (SlotMachine_GetVisibleReelSymbol(param1, v7, v5 - v0) == param2) {
                param0->unk_14 = v5;
                param0->unk_18 = v0;
                return 1;
            }
        }

        for (v0 = 1; v0 <= v6; v0++) {
            if (SlotMachine_GetVisibleReelSymbol(param1, v7, v3 - v0) == param2) {
                param0->unk_14 = v3;
                param0->unk_18 = v0;
                return 1;
            }
        }
    } else {
        for (v0 = 1; v0 <= v6; v0++) {
            if (SlotMachine_GetVisibleReelSymbol(param1, v7, v5 - v0) == param2) {
                param0->unk_14 = v5;
                param0->unk_18 = v0;
                return 1;
            }
        }

        for (v0 = 1; v0 <= v6; v0++) {
            if (SlotMachine_GetVisibleReelSymbol(param1, v7, v3 - v0) == param2) {
                param0->unk_14 = v3;
                param0->unk_18 = v0;
                return 1;
            }
        }

        for (v0 = 1; v0 <= v6; v0++) {
            if (SlotMachine_GetVisibleReelSymbol(param1, v7, v4 - v0) == param2) {
                param0->unk_14 = v4;
                param0->unk_18 = v0;
                return 1;
            }
        }
    }

    return 0;
}

static int ov101_021D3738(SlotReelController *param0, SlotMachine *param1, SlotSymbol param2)
{
    int v0, v1, v2;
    int v3 = param0->unk_10;

    v2 = 4;

    if (param1->fullReelSlipEnabled == 1) {
        v2 = 21;
    }

    for (v0 = 0; v0 <= v2; v0++) {
        if (SlotMachine_GetVisibleReelSymbol(param1, v3, 2 - v0) == param2) {
            param0->unk_14 = 2;
            param0->unk_18 = v0;
            return 1;
        }
    }

    return 0;
}

static void ov101_021D3780(SlotReelController *param0, SlotMachine *param1)
{
    int v0, v1;

    v1 = ov101_021D38E4(param1);

    if ((param0->unk_10 != 0) && (v1 < 2)) {
        return;
    }

    if ((param0->unk_10 == 0) && (v1 < 2)) {
        for (v0 = 0; v0 <= 21; v0++) {
            if (ov101_021D3AF0(param1, v0) == 0) {
                param0->unk_18 = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);
        return;
    }

    switch (param0->unk_10) {
    case 0:
        for (v0 = 1; v0 <= 21; v0++) {
            if (ov101_021D3B50(param0, param1, v0) == 0) {
                param0->unk_18 = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);
        return;
    case 1:
        for (v0 = 1; v0 <= 21; v0++) {
            if (ov101_021D3C9C(param0, param1, v0) == 0) {
                param0->unk_18 = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);

        break;
    case 2:
        for (v0 = 1; v0 <= 21; v0++) {
            if (ov101_021D3DD4(param0, param1, v0) == 0) {
                param0->unk_18 = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);
        break;
    }

    GF_ASSERT(FALSE);
}

static void ov101_021D3830(SlotReelController *param0, SlotMachine *param1)
{
    int v0, v1;

    v1 = ov101_021D38E4(param1);

    if ((param0->unk_10 != 0) && (v1 < 2)) {
        return;
    }

    if ((param0->unk_10 == 0) && (v1 < 2)) {
        for (v0 = 0; v0 < 21; v0++) {
            if (SlotMachine_GetVisibleReelSymbol(param1, 0, 2 - v0) != 3) {
                param0->unk_18 = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);
    }

    switch (param0->unk_10) {
    case 0:
        for (v0 = 0; v0 < 21; v0++) {
            if (ov101_021D3F0C(param0, param1, v0) == 0) {
                param0->unk_18 = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);
        return;
    case 1:
        for (v0 = 0; v0 <= 21; v0++) {
            if (ov101_021D3F58(param0, param1, v0) == 0) {
                param0->unk_18 = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);
        return;
    case 2:
        for (v0 = 0; v0 <= 21; v0++) {
            if (ov101_021D3FA0(param0, param1, v0) == 0) {
                param0->unk_18 = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);
    }

    GF_ASSERT(FALSE);
}

static int ov101_021D38E4(SlotMachine *param0)
{
    int v0 = 0, v1 = 0;

    do {
        if (param0->reelStates[v0] != 1) {
            v1++;
        }

        v0++;
    } while (v0 < 3);

    return v1;
}

static int ov101_021D38FC(SlotReelController *param0, SlotMachine *param1)
{
    switch (param0->unk_10) {
    case 0:
        if ((param1->reelStates[1] != 1) || (param1->reelStates[2] != 1)) {
            return 0;
        }

        break;
    case 1:
        if ((param1->reelStates[0] != 1) || (param1->reelStates[2] != 1)) {
            return 0;
        }

        break;
    case 2:
        if ((param1->reelStates[0] != 1) || (param1->reelStates[1] != 1)) {
            return 0;
        }

        break;
    }

    return 1;
}

static int ov101_021D394C(SlotReelController *param0, SlotMachine *param1, int *param2, int *param3, int *param4)
{
    SlotReelState v0 = param1->reelStates[0];
    SlotReelState v1 = param1->reelStates[1];
    SlotReelState v2 = param1->reelStates[2];
    SlotReelController *v3 = &param1->reelControllers[0];
    SlotReelController *v4 = &param1->reelControllers[1];
    SlotReelController *v5 = &param1->reelControllers[2];
    int v6 = v3->unk_14;
    int v7 = v4->unk_14;
    int v8 = v5->unk_14;

    *param2 = 0;
    *param3 = 0;
    *param4 = 0;

    switch (param0->unk_10) {
    case 0:
        if ((v1 != 1) && (v2 != 1)) {
            if (v7 == v8) {
                *param2 = v7;
                return 1;
            }

            if (v8 == 1) {
                *param2 = 3;
                return 1;
            }

            *param2 = 1;
            return 1;
        }

        if (v1 != 1) {
            if (v7 == 2) {
                *param2 = 1;
                *param3 = 2;
                *param4 = 3;
                return 1;
            }

            *param2 = v7;
            return 1;
        }

        if (v8 == 2) {
            *param2 = v8;
            return 1;
        }

        *param2 = 1;
        *param3 = 3;
        return 1;
    case 1:
        if ((v0 != 1) && (v2 != 1)) {
            if (v6 == v8) {
                *param2 = v6;
                return 1;
            }

            *param2 = 2;
            return 1;
        }

        if (v0 != 1) {
            if (v6 == 2) {
                *param2 = 2;
                return 1;
            }

            if (v6 == 1) {
                *param2 = 1;
                *param3 = 2;
                return 1;
            }

            *param2 = 2;
            *param3 = 3;
            return 1;
        }

        if (v8 == 2) {
            *param2 = 2;
            return 1;
        }

        if (v8 == 1) {
            *param2 = 1;
            *param3 = 2;
            return 1;
        }

        *param2 = 2;
        *param3 = 3;
        return 1;
    case 2:
        if ((v0 != 1) && (v1 != 1)) {
            if (v6 == v7) {
                *param2 = v6;
                return 1;
            }

            if (v6 == 1) {
                *param2 = 3;
            } else {
                *param2 = 1;
            }

            return 1;
        }

        if (v0 != 1) {
            if (v6 == 2) {
                *param2 = 2;
                return 1;
            }

            *param2 = 1;
            *param3 = 3;
            return 1;
        }

        if (v7 == 2) {
            *param2 = 1;
            *param3 = 2;
            *param4 = 3;
            return 1;
        }

        *param2 = v7;
        return 1;
    }

    GF_ASSERT(FALSE);
    return 0;
}

static int ov101_021D3AF0(SlotMachine *param0, int param1)
{
    u32 v0 = SlotMachine_GetVisibleReelSymbol(param0, 0, 1 - param1);

    if (v0 == 3) {
        return 1;
    }

    v0 = SlotMachine_GetVisibleReelSymbol(param0, 0, 2 - param1);

    if (v0 == 3) {
        return 1;
    }

    v0 = SlotMachine_GetVisibleReelSymbol(param0, 0, 3 - param1);

    if (v0 == 3) {
        return 1;
    }

    return 0;
}

static int ov101_021D3B34(SlotMachine *param0, int param1, SlotSymbol param2)
{
    if (param2 == 3) {
        return 1;
    }

    if (ov101_021D3AF0(param0, param1) == 0) {
        return 1;
    }

    return 0;
}

static int ov101_021D3B50(SlotReelController *param0, SlotMachine *param1, int param2)
{
    u32 v0, v1, v2;
    int v3 = param1->reelControllers[1].unk_18;
    int v4 = param1->reelControllers[2].unk_18;

    v0 = SlotMachine_GetVisibleReelSymbol(param1, 0, 1 - param2);
    v1 = SlotMachine_GetVisibleReelSymbol(param1, 1, 1 - v3);
    v2 = SlotMachine_GetVisibleReelSymbol(param1, 2, 1 - v4);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return 1;
    }

    v0 = SlotMachine_GetVisibleReelSymbol(param1, 0, 2 - param2);
    v1 = SlotMachine_GetVisibleReelSymbol(param1, 1, 2 - v3);
    v2 = SlotMachine_GetVisibleReelSymbol(param1, 2, 2 - v4);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return 1;
    }

    v0 = SlotMachine_GetVisibleReelSymbol(param1, 0, 3 - param2);
    v1 = SlotMachine_GetVisibleReelSymbol(param1, 1, 3 - v3);
    v2 = SlotMachine_GetVisibleReelSymbol(param1, 2, 3 - v4);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return 1;
    }

    v0 = SlotMachine_GetVisibleReelSymbol(param1, 0, 1 - param2);
    v1 = SlotMachine_GetVisibleReelSymbol(param1, 1, 2 - v3);
    v2 = SlotMachine_GetVisibleReelSymbol(param1, 2, 3 - v4);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return 1;
    }

    v0 = SlotMachine_GetVisibleReelSymbol(param1, 0, 3 - param2);
    v1 = SlotMachine_GetVisibleReelSymbol(param1, 1, 2 - v3);
    v2 = SlotMachine_GetVisibleReelSymbol(param1, 2, 1 - v4);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return 1;
    }

    return 0;
}

static int ov101_021D3C9C(SlotReelController *param0, SlotMachine *param1, int param2)
{
    u32 v0, v1, v2;
    int v3 = param1->reelControllers[0].unk_18;
    int v4 = param1->reelControllers[2].unk_18;

    v0 = SlotMachine_GetVisibleReelSymbol(param1, 0, 1 - v3);
    v1 = SlotMachine_GetVisibleReelSymbol(param1, 1, 1 - param2);
    v2 = SlotMachine_GetVisibleReelSymbol(param1, 2, 1 - v4);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    v0 = SlotMachine_GetVisibleReelSymbol(param1, 0, 2 - v3);
    v1 = SlotMachine_GetVisibleReelSymbol(param1, 1, 2 - param2);
    v2 = SlotMachine_GetVisibleReelSymbol(param1, 2, 2 - v4);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    v0 = SlotMachine_GetVisibleReelSymbol(param1, 0, 3 - v3);
    v1 = SlotMachine_GetVisibleReelSymbol(param1, 1, 3 - param2);
    v2 = SlotMachine_GetVisibleReelSymbol(param1, 2, 3 - v4);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    v0 = SlotMachine_GetVisibleReelSymbol(param1, 0, 1 - v3);
    v1 = SlotMachine_GetVisibleReelSymbol(param1, 1, 2 - param2);
    v2 = SlotMachine_GetVisibleReelSymbol(param1, 2, 3 - v4);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    v0 = SlotMachine_GetVisibleReelSymbol(param1, 0, 3 - v3);
    v1 = SlotMachine_GetVisibleReelSymbol(param1, 1, 2 - param2);
    v2 = SlotMachine_GetVisibleReelSymbol(param1, 2, 1 - v4);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    return 0;
}

static int ov101_021D3DD4(SlotReelController *param0, SlotMachine *param1, int param2)
{
    u32 v0, v1, v2;
    int v3 = param1->reelControllers[0].unk_18;
    int v4 = param1->reelControllers[1].unk_18;

    v0 = SlotMachine_GetVisibleReelSymbol(param1, 0, 1 - v3);
    v1 = SlotMachine_GetVisibleReelSymbol(param1, 1, 1 - v4);
    v2 = SlotMachine_GetVisibleReelSymbol(param1, 2, 1 - param2);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    v0 = SlotMachine_GetVisibleReelSymbol(param1, 0, 2 - v3);
    v1 = SlotMachine_GetVisibleReelSymbol(param1, 1, 2 - v4);
    v2 = SlotMachine_GetVisibleReelSymbol(param1, 2, 2 - param2);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    v0 = SlotMachine_GetVisibleReelSymbol(param1, 0, 3 - v3);
    v1 = SlotMachine_GetVisibleReelSymbol(param1, 1, 3 - v4);
    v2 = SlotMachine_GetVisibleReelSymbol(param1, 2, 3 - param2);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    v0 = SlotMachine_GetVisibleReelSymbol(param1, 0, 1 - v3);
    v1 = SlotMachine_GetVisibleReelSymbol(param1, 1, 2 - v4);
    v2 = SlotMachine_GetVisibleReelSymbol(param1, 2, 3 - param2);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    v0 = SlotMachine_GetVisibleReelSymbol(param1, 0, 3 - v3);
    v1 = SlotMachine_GetVisibleReelSymbol(param1, 1, 2 - v4);
    v2 = SlotMachine_GetVisibleReelSymbol(param1, 2, 1 - param2);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    return 0;
}

static int ov101_021D3F0C(SlotReelController *param0, SlotMachine *param1, int param2)
{
    u32 v0, v1, v2;
    int v3 = param1->reelControllers[1].unk_18;
    int v4 = param1->reelControllers[2].unk_18;

    v0 = SlotMachine_GetVisibleReelSymbol(param1, 0, 2 - param2);
    v1 = SlotMachine_GetVisibleReelSymbol(param1, 1, 2 - v3);
    v2 = SlotMachine_GetVisibleReelSymbol(param1, 2, 2 - v4);

    if ((v0 == 3) || (v0 == v1) && (v0 == v2)) {
        return 1;
    }

    return 0;
}

static int ov101_021D3F58(SlotReelController *param0, SlotMachine *param1, int param2)
{
    u32 v0, v1, v2;
    int v3 = param1->reelControllers[0].unk_18;
    int v4 = param1->reelControllers[2].unk_18;

    v0 = SlotMachine_GetVisibleReelSymbol(param1, 0, 2 - v3);
    v1 = SlotMachine_GetVisibleReelSymbol(param1, 1, 2 - param2);
    v2 = SlotMachine_GetVisibleReelSymbol(param1, 2, 2 - v4);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    return 0;
}

static int ov101_021D3FA0(SlotReelController *param0, SlotMachine *param1, int param2)
{
    u32 v0, v1, v2;
    int v3 = param1->reelControllers[0].unk_18;
    int v4 = param1->reelControllers[1].unk_18;

    v0 = SlotMachine_GetVisibleReelSymbol(param1, 0, 2 - v3);
    v1 = SlotMachine_GetVisibleReelSymbol(param1, 1, 2 - v4);
    v2 = SlotMachine_GetVisibleReelSymbol(param1, 2, 2 - param2);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    return 0;
}

static void SlotMachine_AdvanceReel(SlotMachine *machine, SlotReel reel, fx32 distance)
{
    machine->reelPositions[reel] += distance;
    machine->reelPositions[reel] %= (FX32_ONE * (21 * 32));
    machine->reelSymbolIndices[reel] = 21 - (((machine->reelPositions[reel]) / FX32_ONE) / 32);
}

static fx32 SlotMachine_AdvanceReelToBoundary(SlotMachine *machine, SlotReel reel, fx32 maxDistance)
{
    fx32 distanceToBoundary;

    distanceToBoundary = machine->reelPositions[reel] % (FX32_ONE * 32);

    if (distanceToBoundary) {
        if (distanceToBoundary < maxDistance) {
            maxDistance = distanceToBoundary;
        }

        SlotMachine_AdvanceReel(machine, reel, maxDistance);
        distanceToBoundary = machine->reelPositions[reel] % (FX32_ONE * 32);
    }

    return distanceToBoundary;
}

static u32 SlotMachine_RollPercent(SlotMachine *machine)
{
    return ((u32)LCRNG_Next()) % 100;
}

static int SlotMachine_TakeWeightedOutcome(u32 weight, u32 *roll)
{
    u32 previousRoll = *roll;

    (*roll) -= weight;

    if ((int)(*roll) < 0) {
        (*roll) = 0;
    }

    if (previousRoll < weight) {
        return 1;
    }

    return 0;
}

static int SlotMachine_RollRegularOutcome(SlotMachine *machine)
{
    u32 roll = SlotMachine_RollPercent(machine);
    u32 chance = sRegularOutcomeChance[machine->machineClass];

    if (chance > roll) {
        return 1;
    }

    return 0;
}

static int SlotMachine_SelectRegularOutcome(SlotMachine *machine)
{
    machine->outcomeFlags = 0;

    if (SlotMachine_RollRegularOutcome(machine) == 1) {
        u32 roll = SlotMachine_RollPercent(machine);
        const SlotOutcomeChances *weights = &sRegularOutcomeWeights[machine->machineClass];

        machine->unk_470++;

        if (SlotMachine_TakeWeightedOutcome(weights->pokeBall.clefairyWeight, &roll)) {
            machine->outcomeFlags |= SLOT_OUTCOME_CLEFAIRY_POKE_BALL;
            machine->unk_4A0++;
            return 1;
        }

        if (SlotMachine_TakeWeightedOutcome(weights->pokeBall.regularWeight, &roll)) {
            machine->outcomeFlags |= SLOT_OUTCOME_POKE_BALL;
            machine->unk_49C++;
            return 1;
        }

        if (SlotMachine_TakeWeightedOutcome(weights->moonStone.clefairyWeight, &roll)) {
            machine->outcomeFlags |= SLOT_OUTCOME_CLEFAIRY_MOON_STONE;
            machine->unk_4B0++;
            return 1;
        }

        if (SlotMachine_TakeWeightedOutcome(weights->moonStone.regularWeight, &roll)) {
            machine->outcomeFlags |= SLOT_OUTCOME_MOON_STONE;
            machine->unk_4AC++;
            return 1;
        }

        if (SlotMachine_TakeWeightedOutcome(weights->pikachu.clefairyWeight, &roll)) {
            machine->outcomeFlags |= SLOT_OUTCOME_CLEFAIRY_PIKACHU;
            machine->unk_4A8++;
            return 1;
        }

        if (SlotMachine_TakeWeightedOutcome(weights->pikachu.regularWeight, &roll)) {
            machine->outcomeFlags |= SLOT_OUTCOME_PIKACHU;
            machine->unk_4A4++;
            return 1;
        }

        if (SlotMachine_TakeWeightedOutcome(weights->replay.clefairyWeight, &roll)) {
            machine->outcomeFlags |= SLOT_OUTCOME_CLEFAIRY_REPLAY;
            machine->unk_498++;
            return 1;
        }

        machine->outcomeFlags |= SLOT_OUTCOME_REPLAY;
        machine->unk_494++;

        return 1;
    }

    return 0;
}

static int SlotMachine_ShouldUseSpecificBall(SlotMachine *machine)
{
    u32 roll = SlotMachine_RollPercent(machine);
    u32 chance = sSpecificBallChance[machine->machineClass];

    if (roll < chance) {
        return 1;
    }

    return 0;
}

static void SlotMachine_SelectClefairyProfile(SlotMachine *machine)
{
    int i;
    u32 roll = SlotMachine_RollPercent(machine);
    const ClefairyProfileChance *profileWeights = sClefairyProfileWeights[machine->machineClass];

    for (i = 0; i < CLEFAIRY_PROFILE_COUNT; i++) {
        if (SlotMachine_TakeWeightedOutcome(profileWeights[i].weight, &roll) == 1) {
            machine->clefairyProfile = profileWeights[i].profile;
            machine->clefairyKind = profileWeights[i].kind;
            machine->unk_18 = sClefairyRepeatChance[machine->clefairyProfile];

            switch (machine->clefairyKind) {
            case CLEFAIRY_KIND_DITTO:
                machine->unk_478++;
                break;
            case CLEFAIRY_KIND_NORMAL:
                machine->unk_47C++;
                break;
            case CLEFAIRY_KIND_SHINY:
                machine->unk_480++;
                break;
            }

            return;
        }
    }

    i--;

    machine->clefairyProfile = profileWeights[i].profile;
    machine->clefairyKind = profileWeights[i].kind;
    machine->unk_18 = sClefairyRepeatChance[machine->clefairyProfile];

    GF_ASSERT(FALSE);
}

static void SlotMachine_SelectClefairyAnimation(SlotMachine *param0)
{
    u32 v0 = 0, v1 = SlotMachine_RollPercent(param0);
    const UnkStruct_ov101_021D9784 *v2 = sClefairyAnimationWeights[param0->machineClass][param0->clefairyKind];

    do {
        if (SlotMachine_TakeWeightedOutcome(v2[v0].unk_00, &v1) == 1) {
            param0->unk_13C.unk_1C = v2[v0].unk_04;

            switch (param0->unk_13C.unk_1C) {
            case UnkEnum_ov101_021D6764_00:
                param0->unk_488++;
                break;
            case UnkEnum_ov101_021D6764_01:
                param0->unk_484++;
                break;
            case UnkEnum_ov101_021D6764_02:
                param0->unk_48C++;
                break;
            }

            return;
        }

        v0++;
    } while (v0 < UnkEnum_ov101_021D6764_03);

    param0->unk_13C.unk_1C = UnkEnum_ov101_021D6764_01;
    GF_ASSERT(FALSE);
}

static int SlotMachine_RollClefairyMinorOutcome(SlotMachine *machine)
{
    u32 chance = sClefairyMinorOutcomeChance[machine->machineClass];
    u32 roll = SlotMachine_RollPercent(machine);

    if (roll < chance) {
        return 1;
    }

    return 0;
}

static void SlotMachine_SelectClefairySpinOutcome(SlotMachine *machine)
{
    const u32 *weights = sClefairyMinorOutcomeWeights[machine->machineClass];
    u32 roll = SlotMachine_RollPercent(machine);

    machine->outcomeFlags = 0;

    if (SlotMachine_RollClefairyMinorOutcome(machine) == 0) {
        machine->unk_474++;

        switch (machine->clefairyProfile) {
        case CLEFAIRY_PROFILE_SEVEN_LOW_REPEAT:
        case CLEFAIRY_PROFILE_SEVEN_MEDIUM_REPEAT:
        case CLEFAIRY_PROFILE_SEVEN_HIGH_REPEAT:
            machine->outcomeFlags |= SLOT_OUTCOME_SEVEN;
            machine->unk_4B8++;
            return;
        case CLEFAIRY_PROFILE_GALACTIC_LOW_REPEAT:
        case CLEFAIRY_PROFILE_GALACTIC_MEDIUM_REPEAT:
        case CLEFAIRY_PROFILE_GALACTIC_HIGH_REPEAT:
            machine->outcomeFlags |= SLOT_OUTCOME_GALACTIC;
            machine->unk_4B4++;
            return;
        }

        GF_ASSERT(FALSE);
        machine->outcomeFlags |= SLOT_OUTCOME_SEVEN;
        return;
    }

    if (SlotMachine_TakeWeightedOutcome(weights[0], &roll) == 1) {
        machine->outcomeFlags |= SLOT_OUTCOME_POKE_BALL;
        machine->unk_49C++;
        return;
    }

    if (SlotMachine_TakeWeightedOutcome(weights[1], &roll) == 1) {
        machine->outcomeFlags |= SLOT_OUTCOME_MOON_STONE;
        machine->unk_4AC++;
        return;
    }

    if (SlotMachine_TakeWeightedOutcome(weights[1], &roll) == 1) {
        machine->outcomeFlags |= SLOT_OUTCOME_PIKACHU;
        machine->unk_4A4++;
        return;
    }

    machine->outcomeFlags = SLOT_OUTCOME_REPLAY;
    machine->unk_494++;
}

static int SlotMachine_RollWhiteMoon(SlotMachine *machine)
{
    u32 roll = SlotMachine_RollPercent(machine);
    u32 chance = sWhiteMoonChance[machine->machineClass];

    if (roll < chance) {
        return 1;
    }

    return 0;
}

static int SlotMachine_RollRedMoon(SlotMachine *machine)
{
    u32 roll = SlotMachine_RollPercent(machine);
    u32 chance = sRedMoonChance[machine->machineClass];

    if (roll < chance) {
        return 1;
    }

    return 0;
}

static int SlotMachine_RollBonusContinuation(SlotMachine *machine)
{
    u32 repeatChance = machine->unk_18;
    u32 roll = SlotMachine_RollPercent(machine);

    if (roll < repeatChance) {
        return 1;
    }

    return 0;
}

static void SlotMachine_ApplyRepeatChanceDecay(SlotMachine *machine)
{
    u32 repeatChance = machine->unk_18;
    u32 roll = SlotMachine_RollPercent(machine);
    const u32 *decayWeights = sRepeatChanceDecayWeights[machine->machineClass];

    if (machine->unk_28 == 2) {
        repeatChance -= 10;
    } else {
        if (SlotMachine_TakeWeightedOutcome(decayWeights[0], &roll) == 1) {
            repeatChance -= 10;
        } else if (SlotMachine_TakeWeightedOutcome(decayWeights[1], &roll) == 1) {
            repeatChance -= 5;
        }
    }

    if ((int)repeatChance < 0) {
        repeatChance = 0;
    }

    machine->unk_18 = repeatChance;
}

static BonusTransition SlotMachine_SelectBonusTransition(SlotMachine *machine)
{
    int i;
    u32 repeatChance = machine->unk_18;
    u32 roll = SlotMachine_RollPercent(machine);
    const UnkStruct_ov101_021D9AE4 *transitionWeights = sBonusTransitionWeights[machine->machineClass];

    for (i = 0; i < UnkEnum_ov101_021D9AE4_09; i++) {
        if (repeatChance >= transitionWeights[i].unk_00) {
            if (SlotMachine_TakeWeightedOutcome(transitionWeights[i].unk_04, &roll) == 1) {
                return BONUS_TRANSITION_SPECIAL;
            }

            if (SlotMachine_TakeWeightedOutcome(transitionWeights[i].unk_08, &roll) == 1) {
                return BONUS_TRANSITION_CONTINUE;
            }

            return BONUS_TRANSITION_STANDARD;
        }
    }

    GF_ASSERT(FALSE);
    return BONUS_TRANSITION_CONTINUE;
}

static void SlotMachine_ChooseBonusStopOrder(SlotMachine *machine)
{
    machine->unk_34 = LCRNG_Next() % 6;
}

static void ov101_021D45C4(SlotMachine *param0)
{
    UnkStruct_ov101_021D4714 *v0 = &param0->unk_120;

    v0->unk_00 = 0;
    v0->unk_04 = 0;
    v0->unk_0C = param0;
    v0->unk_10 = SysTask_Start(ov101_021D4614, v0, 138);
}

static void ov101_021D45E8(SlotMachine *param0)
{
    SysTask_Done(param0->unk_120.unk_10);
}

static void ov101_021D45F8(SlotMachine *param0)
{
    param0->unk_120.unk_04 = 0;
    param0->unk_120.unk_08 = 0;
    param0->unk_120.unk_00 = 1;
}

static int ov101_021D460C(SlotMachine *param0)
{
    return param0->unk_120.unk_04;
}

static void ov101_021D4614(SysTask *param0, void *param1)
{
    int v0;
    UnkStruct_ov101_021D4714 *v1 = param1;
    SlotMachine *v2 = v1->unk_0C;

    switch (v1->unk_00) {
    case 0:
        break;
    case 1:
        ov101_021D4714(v1);
        v1->unk_00++;
        break;
    case 2:
        if (((v1->unk_14 != NULL) && (ov101_021D505C(v1->unk_14) != 1)) || ((v1->unk_18 != NULL) && (ov101_021D505C(v1->unk_18) != 1))) {
            break;
        }

        v1->unk_00++;
    case 3:
        if (ov101_021D55F8(PAD_BUTTON_X) || (v2->payout == 0)) {
            Sound_PlayEffect(SEQ_SE_DP_DENSI16);
            v2->coins += v2->payout;

            if (v2->coins >= 50000) {
                v2->coins = 50000;
            }

            if (v2->unk_08 == 1) {
                v2->unk_14 += v2->payout;
            }

            v2->payout = 0;

            if (v1->unk_14 != NULL) {
                OverworldAnimManager_Finish(v1->unk_14);
                v1->unk_14 = NULL;
            }

            if (v1->unk_18 != NULL) {
                OverworldAnimManager_Finish(v1->unk_18);
                v1->unk_18 = NULL;
            }

            v1->unk_04 = 1;
            v1->unk_00 = 0;

            return;
        }

        v0 = 0x3;

        if (gSystem.heldKeys & (PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_X | PAD_BUTTON_Y)) {
            v0 = 0x1;
        }

        v1->unk_08++;

        if ((v1->unk_08 & v0) == 0) {
            v2->payout--;
            v2->coins++;

            if (v2->coins >= 50000) {
                v2->coins = 50000;
            }

            Sound_PlayEffect(SEQ_SE_DP_DENSI16);

            if (v2->unk_08 == 1) {
                v2->unk_14++;
            }
        }
    }
}

static void ov101_021D4714(UnkStruct_ov101_021D4714 *param0)
{
    int v0;
    SlotMachine *v1 = param0->unk_0C;
    u32 v2 = v1->winningLines;

    GF_ASSERT(v2 != 0);

    for (v0 = 0; v0 < UnkEnum_ov101_021D4F58_05; v0++, v2 >>= 1) {
        if (v2 & 0x1) {
            if (param0->unk_14 == NULL) {
                param0->unk_14 = ov101_021D5028(v1, v0, v1->payout);
            } else if (param0->unk_18 == NULL) {
                param0->unk_18 = ov101_021D5028(v1, v0, v1->payout);
            } else {
                GF_ASSERT(FALSE);
            }
        }
    }
}

static void ov101_021D4764(SlotMachine *param0)
{
    UnkStruct_ov101_021D4764 *v0 = &param0->unk_13C;

    v0->unk_00 = 0;
    v0->unk_04 = 0;
    v0->unk_20 = param0;
    v0->unk_24 = SysTask_Start(ov101_021D4824, v0, 132);
}

static void ov101_021D4788(SlotMachine *param0)
{
    UnkStruct_ov101_021D4764 *v0 = &param0->unk_13C;
    SysTask_Done(v0->unk_24);
}

static void ov101_021D4798(SlotMachine *param0, u32 param1)
{
    UnkStruct_ov101_021D4764 *v0 = &param0->unk_13C;

    v0->unk_00 = param1;
    v0->unk_04 = 0;
    v0->unk_08 = 0;
    v0->unk_10 = 0;
}

static int ov101_021D47AC(SlotMachine *param0)
{
    UnkStruct_ov101_021D4764 *v0 = &param0->unk_13C;
    return v0->unk_08;
}

static void ov101_021D47B4(SlotMachine *param0)
{
    param0->unk_13C.unk_0C = 0;
    param0->unk_13C.unk_38 = ov101_021D7228(param0);
    param0->unk_13C.unk_3C = ov101_021D73B4(param0);
    param0->unk_13C.unk_40 = ov101_021D7550(param0);
    param0->unk_13C.unk_44 = ov101_021D76B4(param0);
}

static void ov101_021D47F0(SlotMachine *param0)
{
    param0->unk_13C.unk_0C = 1;

    OverworldAnimManager_Finish(param0->unk_13C.unk_38);
    OverworldAnimManager_Finish(param0->unk_13C.unk_3C);
    OverworldAnimManager_Finish(param0->unk_13C.unk_40);
    OverworldAnimManager_Finish(param0->unk_13C.unk_44);
}

static void ov101_021D4824(SysTask *param0, void *param1)
{
    int v0;
    UnkStruct_ov101_021D4764 *v1 = param1;

    int (*const *v2)(UnkStruct_ov101_021D4764 *);

    do {
        v2 = Unk_ov101_021D8774[v1->unk_00];
        v0 = v2[v1->unk_04](v1);
    } while (v0 == 1);
}

static int ov101_021D4844(UnkStruct_ov101_021D4764 *param0)
{
    param0->unk_28 = ov101_021D5D58(param0->unk_20, param0->unk_18);
    param0->unk_04++;

    return 0;
}

static int ov101_021D485C(UnkStruct_ov101_021D4764 *param0)
{
    if (ov101_021D5DC4(param0->unk_28) == 0) {
        return 0;
    }

    ov101_021D5D90(param0->unk_28, UnkEnum_ov101_021D5D90_01);
    param0->unk_04++;

    return 0;
}

static int ov101_021D4880(UnkStruct_ov101_021D4764 *param0)
{
    if (ov101_021D5DC4(param0->unk_28) == 0) {
        return 0;
    }

    ov101_021D5D90(param0->unk_28, UnkEnum_ov101_021D5D90_05);
    param0->unk_08 = 1;
    param0->unk_04++;

    return 0;
}

static int ov101_021D48A8(UnkStruct_ov101_021D4764 *param0)
{
    return 0;
}

static int (*const Unk_ov101_021D8648[])(UnkStruct_ov101_021D4764 *) = {
    ov101_021D48A8,
};

static int (*const Unk_ov101_021D8690[])(UnkStruct_ov101_021D4764 *) = {
    ov101_021D4844,
    ov101_021D485C,
    ov101_021D4880,
    ov101_021D48A8,
};

static int ov101_021D48AC(UnkStruct_ov101_021D4764 *param0)
{
    ov101_021D5D90(param0->unk_28, UnkEnum_ov101_021D5D90_04);
    param0->unk_04++;
    return 0;
}

static int ov101_021D48C4(UnkStruct_ov101_021D4764 *param0)
{
    if (ov101_021D5DC4(param0->unk_28) == 1) {
        OverworldAnimManager_Finish(param0->unk_28);
        param0->unk_08 = 1;
        param0->unk_04++;
    }

    return 0;
}

static int (*const Unk_ov101_021D8678[])(UnkStruct_ov101_021D4764 *work) = {
    ov101_021D48AC,
    ov101_021D48C4,
    ov101_021D48A8,
};

static int ov101_021D48E8(UnkStruct_ov101_021D4764 *param0)
{
    ov101_021D5D90(param0->unk_28, UnkEnum_ov101_021D5D90_02);
    param0->unk_04++;
    return 0;
}

static int ov101_021D4900(UnkStruct_ov101_021D4764 *param0)
{
    if (ov101_021D5DC4(param0->unk_28) == 1) {
        param0->unk_2C = ov101_021D6484(param0->unk_20);
        param0->unk_30 = ov101_021D6764(param0->unk_20, param0->unk_1C);
        param0->unk_04++;
    }

    return 0;
}

static int ov101_021D492C(UnkStruct_ov101_021D4764 *param0)
{
    if (ov101_021D67B0(param0->unk_30) == 1) {
        ov101_021D679C(param0->unk_30, UnkEnum_ov101_021D679C_01);
        ov101_021D5DA4(param0->unk_28, 1);
        param0->unk_04++;
    }

    return 0;
}

static int ov101_021D4954(UnkStruct_ov101_021D4764 *param0)
{
    if (ov101_021D67B0(param0->unk_30) == 1) {
        OverworldAnimManager_Finish(param0->unk_2C);
        param0->unk_08 = 1;
        param0->unk_04++;
    }

    return 0;
}

static int (*const Unk_ov101_021D8714[])(UnkStruct_ov101_021D4764 *) = {
    ov101_021D48E8,
    ov101_021D4900,
    ov101_021D492C,
    ov101_021D4954,
    ov101_021D48A8,
};

static int ov101_021D4978(UnkStruct_ov101_021D4764 *param0)
{
    param0->unk_2C = ov101_021D6484(param0->unk_20);
    ov101_021D679C(param0->unk_30, UnkEnum_ov101_021D679C_02);
    param0->unk_04++;
    return 0;
}

static int ov101_021D4998(UnkStruct_ov101_021D4764 *param0)
{
    if (ov101_021D67B0(param0->unk_30) == 1) {
        OverworldAnimManager_Finish(param0->unk_30);
        OverworldAnimManager_Finish(param0->unk_2C);
        ov101_021D5DA4(param0->unk_28, 0);
        ov101_021D5D90(param0->unk_28, UnkEnum_ov101_021D5D90_03);
        param0->unk_04++;
    }

    return 0;
}

static int ov101_021D49CC(UnkStruct_ov101_021D4764 *param0)
{
    if (ov101_021D5DC4(param0->unk_28) == 1) {
        ov101_021D5D90(param0->unk_28, UnkEnum_ov101_021D5D90_04);
        param0->unk_04++;
    }

    return 0;
}

static int ov101_021D49EC(UnkStruct_ov101_021D4764 *param0)
{
    if (ov101_021D5DC4(param0->unk_28) == 1) {
        OverworldAnimManager_Finish(param0->unk_28);
        param0->unk_08 = 1;
        param0->unk_04++;
    }

    return 0;
}

static int (*const Unk_ov101_021D86EC[])(UnkStruct_ov101_021D4764 *) = {
    ov101_021D4978,
    ov101_021D4998,
    ov101_021D49CC,
    ov101_021D49EC,
    ov101_021D48A8,
};

static int ov101_021D4A10(UnkStruct_ov101_021D4764 *param0)
{
    ov101_021D679C(param0->unk_30, UnkEnum_ov101_021D679C_03);
    param0->unk_34 = ov101_021D6DF0(param0->unk_20);
    param0->unk_10 = 0;
    param0->unk_04++;
    return 0;
}

static int ov101_021D4A30(UnkStruct_ov101_021D4764 *param0)
{
    param0->unk_10++;

    if (param0->unk_10 >= 48) {
        param0->unk_10 = 0;
        param0->unk_04++;
        Sound_PlayPokemonCry(SPECIES_CLEFAIRY, 0);
        ov101_021D679C(param0->unk_30, UnkEnum_ov101_021D679C_04);
    }

    return 0;
}

static int ov101_021D4A5C(UnkStruct_ov101_021D4764 *param0)
{
    if (ov101_021D6E1C(param0->unk_34) == 1) {
        ov101_021D679C(param0->unk_30, UnkEnum_ov101_021D679C_03);
        OverworldAnimManager_Finish(param0->unk_34);
        param0->unk_04++;
        param0->unk_10 = 0;
        param0->unk_08 = 1;
    }

    return 0;
}

static int (*const Unk_ov101_021D86A0[])(UnkStruct_ov101_021D4764 *) = {
    ov101_021D4A10,
    ov101_021D4A30,
    ov101_021D4A5C,
    ov101_021D48A8,
};

static int ov101_021D4A8C(UnkStruct_ov101_021D4764 *param0)
{
    const UnkStruct_ov101_021D87A8 *v0 = &Unk_ov101_021D87A8[param0->unk_20->unk_34];

    param0->unk_04++;
    param0->unk_14 = 0;

    ov101_021D679C(param0->unk_30, v0->unk_0C[param0->unk_14]);

    return 0;
}

static int ov101_021D4AB8(UnkStruct_ov101_021D4764 *param0)
{
    int v0, v1 = 0;

    for (v0 = 0; v0 < 3; v0++) {
        if (param0->unk_20->reelStates[v0] != 1) {
            v1++;
        }
    }

    if ((param0->unk_14 < 2) && (param0->unk_14 != v1)) {
        const UnkStruct_ov101_021D87A8 *v2 = &Unk_ov101_021D87A8[param0->unk_20->unk_34];

        param0->unk_14 = v1;
        ov101_021D679C(param0->unk_30, v2->unk_0C[param0->unk_14]);
    }

    return 0;
}

static int (*const Unk_ov101_021D8684[])(UnkStruct_ov101_021D4764 *) = {
    ov101_021D4A8C,
    ov101_021D4AB8,
    ov101_021D48A8,
};

static int ov101_021D4AFC(UnkStruct_ov101_021D4764 *param0)
{
    ov101_021D679C(param0->unk_30, UnkEnum_ov101_021D679C_03);
    param0->unk_04++;
    return 0;
}

static int (*const Unk_ov101_021D8654[])(UnkStruct_ov101_021D4764 *) = {
    ov101_021D4AFC,
    ov101_021D48A8
};

static int ov101_021D4B14(UnkStruct_ov101_021D4764 *param0)
{
    ov101_021D47F0(param0->unk_20);
    param0->unk_2C = ov101_021D6484(param0->unk_20);
    ov101_021D679C(param0->unk_30, UnkEnum_ov101_021D679C_02);
    param0->unk_04++;
    return 0;
}

static int ov101_021D4B38(UnkStruct_ov101_021D4764 *param0)
{
    if (ov101_021D67B0(param0->unk_30) == 1) {
        OverworldAnimManager_Finish(param0->unk_30);
        OverworldAnimManager_Finish(param0->unk_2C);
        ov101_021D5DA4(param0->unk_28, 0);
        ov101_021D5D90(param0->unk_28, UnkEnum_ov101_021D5D90_03);
        param0->unk_04++;
    }

    return 0;
}

static int ov101_021D4B6C(UnkStruct_ov101_021D4764 *param0)
{
    if (ov101_021D5DC4(param0->unk_28) == 1) {
        ov101_021D72D4(param0->unk_20);
        ov101_021D7460(param0->unk_20);
        ov101_021D77E4(param0->unk_20, UnkEnum_ov101_021D77E4_00);
        ov101_021D77E4(param0->unk_20, UnkEnum_ov101_021D77E4_01);
        param0->unk_04++;
    }

    return 0;
}

static int ov101_021D4BA0(UnkStruct_ov101_021D4764 *param0)
{
    param0->unk_10++;

    if (param0->unk_10 >= 45) {
        param0->unk_10 = 0;
        ov101_021D5D90(param0->unk_28, UnkEnum_ov101_021D5D90_04);
        param0->unk_04++;
    }

    return 0;
}

static int ov101_021D4BC4(UnkStruct_ov101_021D4764 *param0)
{
    if (ov101_021D5DC4(param0->unk_28) == 1) {
        OverworldAnimManager_Finish(param0->unk_28);
        param0->unk_08 = 1;
        param0->unk_04++;
    }

    return 0;
}

static int (*const Unk_ov101_021D8728[])(UnkStruct_ov101_021D4764 *) = {
    ov101_021D4B14,
    ov101_021D4B38,
    ov101_021D4B6C,
    ov101_021D4BA0,
    ov101_021D4BC4,
    ov101_021D48A8,
};

static int ov101_021D4BE8(UnkStruct_ov101_021D4764 *param0)
{
    ov101_021D679C(param0->unk_30, UnkEnum_ov101_021D679C_04);
    param0->unk_08 = 1;
    param0->unk_04++;
    return 0;
}

static int (*const Unk_ov101_021D8664[])(UnkStruct_ov101_021D4764 *) = {
    ov101_021D4BE8,
    ov101_021D48A8
};

static int ov101_021D4C04(UnkStruct_ov101_021D4764 *param0)
{
    ov101_021D679C(param0->unk_30, UnkEnum_ov101_021D679C_08);
    param0->unk_08 = 1;
    param0->unk_04++;
    return 0;
}

static int (*const Unk_ov101_021D865C[])(UnkStruct_ov101_021D4764 *) = {
    ov101_021D4C04,
    ov101_021D48A8,
};

static int ov101_021D4C20(UnkStruct_ov101_021D4764 *param0)
{
    ov101_021D5D90(param0->unk_28, UnkEnum_ov101_021D5D90_06);
    param0->unk_04++;
    param0->unk_08 = 1;
    return 0;
}

static int (*const Unk_ov101_021D864C[])(UnkStruct_ov101_021D4764 *) = {
    ov101_021D4C20,
    ov101_021D48A8
};

static int ov101_021D4C3C(UnkStruct_ov101_021D4764 *param0)
{
    param0->unk_2C = ov101_021D6484(param0->unk_20);
    ov101_021D679C(param0->unk_30, UnkEnum_ov101_021D679C_02);
    param0->unk_0C = 1;
    param0->unk_04++;
    return 0;
}

static int ov101_021D4C60(UnkStruct_ov101_021D4764 *param0)
{
    if (ov101_021D67B0(param0->unk_30) == 1) {
        OverworldAnimManager_Finish(param0->unk_2C);
        OverworldAnimManager_Finish(param0->unk_30);
        ov101_021D5DA4(param0->unk_28, 0);
        ov101_021D5D90(param0->unk_28, UnkEnum_ov101_021D5D90_03);
        param0->unk_10 = 0;
        param0->unk_04++;
    }

    return 0;
}

static int ov101_021D4C98(UnkStruct_ov101_021D4764 *param0)
{
    param0->unk_10++;

    if (param0->unk_10 >= 30) {
        param0->unk_10 = 0;
        param0->unk_04++;
        ov101_021D5D90(param0->unk_28, UnkEnum_ov101_021D5D90_02);
    }

    return 0;
}

static int ov101_021D4CBC(UnkStruct_ov101_021D4764 *param0)
{
    if (ov101_021D5DC4(param0->unk_28) == 1) {
        param0->unk_2C = ov101_021D6484(param0->unk_20);
        param0->unk_30 = ov101_021D6764(param0->unk_20, param0->unk_1C);
        param0->unk_0C = 0;
        param0->unk_04++;
    }

    return 0;
}

static int ov101_021D4CEC(UnkStruct_ov101_021D4764 *param0)
{
    if (ov101_021D67B0(param0->unk_30) == 1) {
        ov101_021D679C(param0->unk_30, UnkEnum_ov101_021D679C_01);
        ov101_021D5DA4(param0->unk_28, 1);
        param0->unk_04++;
    }

    return 0;
}

static int ov101_021D4D14(UnkStruct_ov101_021D4764 *param0)
{
    if (ov101_021D67B0(param0->unk_30) == 1) {
        OverworldAnimManager_Finish(param0->unk_2C);
        param0->unk_08 = 1;
        param0->unk_04++;
    }

    return 0;
}

static int (*const Unk_ov101_021D8758[])(UnkStruct_ov101_021D4764 *) = {
    ov101_021D4C3C,
    ov101_021D4C60,
    ov101_021D4C98,
    ov101_021D4CBC,
    ov101_021D4CEC,
    ov101_021D4D14,
    ov101_021D48A8
};

static int (*const *const Unk_ov101_021D8774[13])(UnkStruct_ov101_021D4764 *) = {
    Unk_ov101_021D8648,
    Unk_ov101_021D8690,
    Unk_ov101_021D8678,
    Unk_ov101_021D8714,
    Unk_ov101_021D86EC,
    Unk_ov101_021D86A0,
    Unk_ov101_021D8684,
    Unk_ov101_021D8654,
    Unk_ov101_021D8728,
    Unk_ov101_021D8664,
    Unk_ov101_021D865C,
    Unk_ov101_021D864C,
    Unk_ov101_021D8758,
};

static void ov101_021D4D38(SlotMachine *param0)
{
    void *v0;
    NNSG2dPaletteData *v1;
    UnkStruct_ov101_021D4F58 *v2 = &param0->unk_184;

    v2->unk_00 = param0;
    v0 = ov101_021D19E4(param0, 3, 0);

    NNS_G2dGetUnpackedPaletteData(v0, &v1);

    ov101_021D4EA8(v1, 0x1, v2->unk_04);
    ov101_021D4EA8(v1, 0x2, v2->unk_A4[UnkEnum_ov101_021D4F58_00]);
    ov101_021D4EA8(v1, 0x3, v2->unk_A4[UnkEnum_ov101_021D4F58_01]);
    ov101_021D4EA8(v1, 0x3, v2->unk_A4[UnkEnum_ov101_021D4F58_02]);
    ov101_021D4EA8(v1, 0x4, v2->unk_A4[UnkEnum_ov101_021D4F58_03]);
    ov101_021D4EA8(v1, 0x4, v2->unk_A4[UnkEnum_ov101_021D4F58_04]);

    Heap_Free(v0);

    v0 = ov101_021D19E4(param0, 5, 0);
    NNS_G2dGetUnpackedPaletteData(v0, &v1);
    ov101_021D4EA8(v1, 0, v2->unk_24);
    Heap_Free(v0);

    v0 = ov101_021D19E4(param0, 6, 0);
    NNS_G2dGetUnpackedPaletteData(v0, &v1);
    ov101_021D4EA8(v1, 0, v2->unk_44);
    Heap_Free(v0);

    v0 = ov101_021D19E4(param0, 7, 0);
    NNS_G2dGetUnpackedPaletteData(v0, &v1);
    ov101_021D4EA8(v1, 0, v2->unk_64);
    Heap_Free(v0);

    v0 = ov101_021D19E4(param0, 74, 0);
    NNS_G2dGetUnpackedPaletteData(v0, &v1);
    ov101_021D4EA8(v1, 0, v2->unk_144[UnkEnum_ov101_021D4F58_00]);
    Heap_Free(v0);

    v0 = ov101_021D19E4(param0, 75, 0);
    NNS_G2dGetUnpackedPaletteData(v0, &v1);
    ov101_021D4EA8(v1, 0, v2->unk_144[UnkEnum_ov101_021D4F58_01]);
    ov101_021D4EA8(v1, 0, v2->unk_144[UnkEnum_ov101_021D4F58_02]);
    Heap_Free(v0);

    v0 = ov101_021D19E4(param0, 76, 0);
    NNS_G2dGetUnpackedPaletteData(v0, &v1);
    ov101_021D4EA8(v1, 0, v2->unk_144[UnkEnum_ov101_021D4F58_03]);
    ov101_021D4EA8(v1, 0, v2->unk_144[UnkEnum_ov101_021D4F58_04]);
    Heap_Free(v0);
}

static void ov101_021D4EA4(SlotMachine *param0)
{
    return;
}

static void ov101_021D4EA8(NNSG2dPaletteData *param0, int param1, u16 *param2)
{
    int v0;
    u16 *v1 = param0->pRawData;

    v1 = &v1[param1 * 16];

    for (v0 = 0; v0 < 16; v0++) {
        param2[v0] = v1[v0];
    }
}

static void ov101_021D4EC0(u16 param0, u16 param1, u16 param2, u16 *param3)
{
    const UnkStruct_ov101_021D4EC0 *v0 = (UnkStruct_ov101_021D4EC0 *)&param0;
    const UnkStruct_ov101_021D4EC0 *v1 = (UnkStruct_ov101_021D4EC0 *)&param1;

    if (param2 > 16) {
        param2 = 16;
    }

    (*param3) = (v0->unk_00_0 + ((v1->unk_00_0 - v0->unk_00_0) * param2 >> 4)) | ((v0->unk_00_5 + ((v1->unk_00_5 - v0->unk_00_5) * param2 >> 4)) << 5) | ((v0->unk_00_10 + ((v1->unk_00_10 - v0->unk_00_10) * param2 >> 4)) << 10);
}

static void ov101_021D4F18(const u16 *param0, const u16 *param1, u16 param2, u16 *param3)
{
    int v0 = 0;

    do {
        ov101_021D4EC0(param0[v0], param1[v0], param2, &param3[v0]);
        v0++;
    } while (v0 < 16);
}

static void ov101_021D4F40(SlotMachine *param0, u32 param1, int param2, u16 *param3)
{
    Bg_LoadPalette(param1, param3, PALETTE_SIZE_BYTES, PLTT_OFFSET(param2));
}

static int Unk_ov101_021D9E60[UnkEnum_ov101_021D4F58_05] = {
    0x2,
    0x3,
    0xc,
    0x4,
    0xb,
};

static void ov101_021D4F58(SlotMachine *param0, UnkEnum_ov101_021D4F58 param1)
{
    UnkStruct_ov101_021D4F58 *v0 = &param0->unk_184;
    int v1 = Unk_ov101_021D9E60[param1];

    ov101_021D4F40(param0, 1, v1, v0->unk_A4[param1]);
}

static void ov101_021D4F78(SlotMachine *param0, UnkEnum_ov101_021D4F58 param1)
{
    UnkStruct_ov101_021D4F58 *v0 = &param0->unk_184;
    int v1 = Unk_ov101_021D9E60[param1];
    const u16 *v2 = v0->unk_A4[param1];
    const u16 *v3 = v0->unk_144[param1];
    u16 *v4 = v0->unk_1E4[param1];

    ov101_021D4F18(v2, v3, 10, v4);
    ov101_021D4F40(param0, 1, v1, v4);
}

static void ov101_021D4FB8(SlotMachine *param0, UnkEnum_ov101_021D4F58 param1)
{
    UnkStruct_ov101_021D4F58 *v0 = &param0->unk_184;
    int v1 = Unk_ov101_021D9E60[param1];
    const u16 *v2 = v0->unk_A4[param1];
    const u16 *v3 = v0->unk_144[param1];
    u16 *v4 = v0->unk_1E4[param1];

    ov101_021D4F18(v2, v3, 12, v4);
    ov101_021D4F40(param0, 1, v1, v4);
}

static void ov101_021D4FF8(SlotMachine *param0)
{
    int v0 = UnkEnum_ov101_021D4F58_00;

    do {
        ov101_021D4F58(param0, v0);
        v0++;
    } while (v0 < UnkEnum_ov101_021D4F58_05);
}

static void ov101_021D5010(SlotMachine *param0)
{
    int v0 = UnkEnum_ov101_021D4F58_00;

    do {
        ov101_021D4F78(param0, v0);
        v0++;
    } while (v0 < UnkEnum_ov101_021D4F58_05);
}

static const OverworldAnimManagerFuncs Unk_ov101_021D86B0;

static OverworldAnimManager *ov101_021D5028(SlotMachine *param0, UnkEnum_ov101_021D4F58 param1, u32 param2)
{
    OverworldAnimManager *v0;
    VecFx32 v1 = { 0, 0, 0 };
    UnkStruct_ov101_021D5068 v2;

    v2.unk_00 = param1;
    v2.unk_04 = param2;
    v2.unk_08 = param0;

    v0 = OverworldAnimManagerList_InitManager(param0->unk_44C, &Unk_ov101_021D86B0, &v1, 0, &v2, 143);

    return v0;
}

static int ov101_021D505C(OverworldAnimManager *param0)
{
    UnkStruct_ov101_021D505C *v0 = OverworldAnimManager_GetFuncsContext(param0);
    return v0->unk_0C;
}

static int ov101_021D5068(OverworldAnimManager *param0, void *param1)
{
    const UnkStruct_ov101_021D5068 *v0;
    UnkStruct_ov101_021D505C *v1 = param1;

    v0 = (const UnkStruct_ov101_021D5068 *)OverworldAnimManager_GetUserData(param0);
    v1->unk_1C = v0->unk_08;
    v1->unk_10 = v0->unk_00;
    v1->unk_14 = v0->unk_04;
    v1->unk_20 = &v1->unk_1C->unk_184;

    return 1;
}

static void ov101_021D508C(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov101_021D505C *v0 = param1;
    ov101_021D4F58(v0->unk_1C, v0->unk_10);
}

static void ov101_021D5098(OverworldAnimManager *param0, void *param1)
{
    int v0;
    UnkStruct_ov101_021D505C *v1 = param1;
    int v2 = Unk_ov101_021D9E60[v1->unk_10];
    u16 *v3 = v1->unk_20->unk_1E4[v1->unk_10];
    const u16 *v4 = v1->unk_20->unk_A4[v1->unk_10];
    const u16 *v5 = v1->unk_20->unk_144[v1->unk_10];

    switch (v1->unk_00) {
    case 0:
        v1->unk_18 += 0x4000;

        if (v1->unk_18 > (FX32_ONE * 16)) {
            v1->unk_18 = (FX32_ONE * 16);
        }

        v0 = ((v1->unk_18) / FX32_ONE);

        if (v0 == 16) {
            v1->unk_00++;
        }

        ov101_021D4F18(v4, v5, v0, v3);
        ov101_021D4F40(v1->unk_1C, 1, v2, v3);
        break;
    case 1:
        v1->unk_18 -= 0x4000;

        if (v1->unk_18 < (FX32_ONE * 0)) {
            v1->unk_18 = (FX32_ONE * 0);
        }

        v0 = ((v1->unk_18) / FX32_ONE);

        if (v0 == 0) {
            v1->unk_04++;

            if (v1->unk_04 >= 4) {
                if (v1->unk_14) {
                    v1->unk_00++;
                    v1->unk_0C = 1;
                } else {
                    v1->unk_00 = 4;
                    v1->unk_0C = 1;
                }
            } else {
                v1->unk_00--;
            }
        }

        ov101_021D4F18(v4, v5, v0, v3);
        ov101_021D4F40(v1->unk_1C, 1, v2, v3);
        break;
    case 2:
        v1->unk_18 += 0x8000;

        if (v1->unk_18 > (FX32_ONE * 16)) {
            v1->unk_18 = (FX32_ONE * 16);
        }

        v0 = ((v1->unk_18) / FX32_ONE);

        if (v0 == 16) {
            v1->unk_00++;
        }

        ov101_021D4F18(v4, v5, v0, v3);
        ov101_021D4F40(v1->unk_1C, 1, v2, v3);
        break;
    case 3:
        v1->unk_18 -= 0x8000;

        if (v1->unk_18 < (FX32_ONE * 0)) {
            v1->unk_18 = (FX32_ONE * 0);
        }

        v0 = ((v1->unk_18) / FX32_ONE);

        if (v0 == 0) {
            v1->unk_00--;
        }

        ov101_021D4F18(v4, v5, v0, v3);
        ov101_021D4F40(v1->unk_1C, 1, v2, v3);
        break;
    case 4:
        break;
    }
}

static const OverworldAnimManagerFuncs Unk_ov101_021D86B0 = {
    sizeof(UnkStruct_ov101_021D505C),
    ov101_021D5068,
    ov101_021D508C,
    ov101_021D5098,
    OverworldAnimManager_DummyRenderFunc
};

static const OverworldAnimManagerFuncs Unk_ov101_021D8700;

static void ov101_021D5200(SlotMachine *param0)
{
    VecFx32 v0 = { 0, 0, 0 };

    GF_ASSERT(param0->unk_120.unk_14 == NULL);
    param0->unk_120.unk_14 = OverworldAnimManagerList_InitManager(param0->unk_44C, &Unk_ov101_021D8700, &v0, 0, param0, 143);
}

static void ov101_021D5244(SlotMachine *param0)
{
    if (param0->unk_120.unk_14 != NULL) {
        OverworldAnimManager_Finish(param0->unk_120.unk_14);
        param0->unk_120.unk_14 = NULL;
    }

    ov101_021D4FF8(param0);
}

#define LB_WAIT_DATA(wait) (1 << 5), (FX32_ONE * (wait)), 0, 0

static const UnkStruct_ov101_021D8938 Unk_ov101_021D8938[] = {
    { LB_WAIT_DATA(30) },
    { (1 << 0), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 0), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(8) },
    { (1 << 1) | (1 << 2), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 1) | (1 << 2), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(8) },
    { (1 << 3) | (1 << 4), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 3) | (1 << 4), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(16) },
    { (1 << 3) | (1 << 4), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 3) | (1 << 4), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(8) },
    { (1 << 1) | (1 << 2), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 1) | (1 << 2), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(8) },
    { (1 << 0), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 0), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(16) },
    { (1 << 1), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 1), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(8) },
    { (1 << 4), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 4), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(8) },
    { (1 << 2), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 2), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(8) },
    { (1 << 3), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 3), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(8) },
    { (1 << 0), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 0), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(16) },
    { (1 << 3), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(1) },
    { (1 << 3), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 1), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(1) },
    { (1 << 1), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 0), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(1) },
    { (1 << 0), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 2), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(1) },
    { (1 << 2), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 4), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(1) },
    { (1 << 4), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(8) },
    { (1 << 2), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(1) },
    { (1 << 2), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 0), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(1) },
    { (1 << 0), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 1), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(1) },
    { (1 << 1), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 3), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(1) },
    { (1 << 3), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(16) },
    { (1 << 6), 1, 0, 0 },
};

static void ov101_021D5268(UnkStruct_ov101_021D5388 *param0)
{
    u32 v0;
    int v1, v2, v3;
    u16 *v4;
    const u16 *v5, *v6;
    const UnkStruct_ov101_021D8938 *v7 = &Unk_ov101_021D8938[param0->unk_04];

    for (v1 = 0, v2 = 1, v0 = (1 << 0); v0 <= (1 << 4); v1++, v0 <<= 1) {
        if (v7->unk_00 & v0) {
            if (param0->unk_08 == 0) {
                param0->unk_14[v1] = v7->unk_04;
                v2 = 0;
            } else {
                if (v7->unk_04 < v7->unk_08) {
                    param0->unk_14[v1] += v7->unk_0C;

                    if (param0->unk_14[v1] >= v7->unk_08) {
                        param0->unk_14[v1] = v7->unk_08;
                    } else {
                        v2 = 0;
                    }
                } else {
                    param0->unk_14[v1] -= v7->unk_0C;

                    if (param0->unk_14[v1] <= v7->unk_08) {
                        param0->unk_14[v1] = v7->unk_08;
                    } else {
                        v2 = 0;
                    }
                }
            }

            v3 = Unk_ov101_021D9E60[v1];
            v5 = param0->unk_2C->unk_A4[v1];
            v6 = param0->unk_2C->unk_144[v1];
            v4 = param0->unk_2C->unk_1E4[v1];

            ov101_021D4F18(v5, v6, ((param0->unk_14[v1]) / FX32_ONE), v4);
            ov101_021D4F40(param0->unk_28, 1, v3, v4);
        }
    }

    for (; v0 <= (1 << 5); v0 <<= 1) {
        if (v7->unk_00 & (1 << 5)) {
            param0->unk_0C += FX32_ONE;

            if (param0->unk_0C >= v7->unk_04) {
                param0->unk_0C = 0;
            } else {
                v2 = 0;
            }
        }
    }

    param0->unk_08 = 1;

    if (v2 == 1) {
        param0->unk_08 = 0;
        param0->unk_04++;
        v7 = &Unk_ov101_021D8938[param0->unk_04];

        if (v7->unk_00 == (1 << 6)) {
            param0->unk_04 = (int)v7->unk_04;
            param0->unk_04 = 0;
        }
    }
}

static int ov101_021D5388(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov101_021D5388 *v0 = param1;

    v0->unk_28 = (SlotMachine *)OverworldAnimManager_GetUserData(param0);
    v0->unk_2C = &v0->unk_28->unk_184;

    return 1;
}

static void ov101_021D53A0(OverworldAnimManager *param0, void *param1)
{
    return;
}

static void ov101_021D53A4(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov101_021D5388 *v0 = param1;
    ov101_021D5268(v0);
}

static const OverworldAnimManagerFuncs Unk_ov101_021D8700 = {
    sizeof(UnkStruct_ov101_021D5388),
    ov101_021D5388,
    ov101_021D53A0,
    ov101_021D53A4,
    OverworldAnimManager_DummyRenderFunc
};

static void ov101_021D53B0(SlotMachine *param0)
{
    UnkStruct_ov101_021D53B0 *v0 = Heap_AllocAtEnd(HEAP_ID_79, sizeof(UnkStruct_ov101_021D53B0));

    v0->unk_00 = 0;
    v0->unk_04 = 0;
    v0->unk_0C = param0;

    SysTask_Start(ov101_021D542C, v0, 143);
}

static void ov101_021D53D4(SlotMachine *param0)
{
    UnkStruct_ov101_021D53B0 *v0 = Heap_AllocAtEnd(HEAP_ID_79, sizeof(UnkStruct_ov101_021D53B0));

    v0->unk_00 = 0;
    v0->unk_04 = 0;
    v0->unk_0C = param0;

    SysTask_Start(ov101_021D548C, v0, 143);
}

static void ov101_021D53F8(SlotMachine *param0, int param1)
{
    UnkStruct_ov101_021D53B0 *v0 = Heap_AllocAtEnd(HEAP_ID_79, sizeof(UnkStruct_ov101_021D53B0));

    v0->unk_00 = 0;
    v0->unk_08 = param1;
    v0->unk_04 = (FX32_ONE * 8);
    v0->unk_0C = param0;

    SysTask_Start(ov101_021D54EC, v0, 143);
    Sound_PlayEffect(SEQ_SE_DP_025);
}

static void ov101_021D542C(SysTask *param0, void *param1)
{
    UnkStruct_ov101_021D53B0 *v0 = param1;
    UnkStruct_ov101_021D4F58 *v1 = &v0->unk_0C->unk_184;
    const u16 *v2 = v1->unk_04;
    const u16 *v3 = v1->unk_24;
    u16 *v4 = v1->unk_84;
    u16 v5;

    v0->unk_04 += 0x800;
    v5 = ((v0->unk_04) / FX32_ONE);

    if (v5 > 16) {
        v5 = 16;
    }

    ov101_021D4F18(v2, v3, v5, v4);
    ov101_021D4F40(v0->unk_0C, 7, 0x1, v4);

    if ((v5 == 16) || (v0->unk_0C->unk_00 == 63)) {
        Heap_Free(v0);
        SysTask_Done(param0);
    }
}

static void ov101_021D548C(SysTask *param0, void *param1)
{
    UnkStruct_ov101_021D53B0 *v0 = param1;
    UnkStruct_ov101_021D4F58 *v1 = &v0->unk_0C->unk_184;
    const u16 *v2 = v1->unk_24;
    const u16 *v3 = v1->unk_04;
    u16 *v4 = v1->unk_84;
    u16 v5;

    v0->unk_04 += 0x800;
    v5 = ((v0->unk_04) / FX32_ONE);

    if (v5 > 16) {
        v5 = 16;
    }

    ov101_021D4F18(v2, v3, v5, v4);
    ov101_021D4F40(v0->unk_0C, 7, 0x1, v4);

    if ((v5 == 16) || (v0->unk_0C->unk_00 == 63)) {
        Heap_Free(v0);
        SysTask_Done(param0);
    }
}

static void ov101_021D54EC(SysTask *param0, void *param1)
{
    UnkStruct_ov101_021D53B0 *v0 = param1;
    UnkStruct_ov101_021D4F58 *v1 = &v0->unk_0C->unk_184;
    const u16 *v2, *v3 = v1->unk_24;
    u16 *v4 = v1->unk_84;
    int v5;

    if (v0->unk_0C->unk_00 == 63) {
        Heap_Free(v0);
        SysTask_Done(param0);
        return;
    }

    if (v0->unk_08 == 0) {
        v2 = v1->unk_44;
    } else {
        v2 = v1->unk_64;
    }

    switch (v0->unk_00) {
    case 0:
        v0->unk_04 += 0x1000;
        v5 = ((v0->unk_04) / FX32_ONE);

        if (v5 > 16) {
            v5 = 16;
            v0->unk_00++;
        }

        ov101_021D4F18(v3, v2, v5, v4);
        ov101_021D4F40(v0->unk_0C, 7, 0x1, v4);
        break;
    case 1:
        v0->unk_04 -= 0x400;
        v5 = ((v0->unk_04) / FX32_ONE);

        if (v5 < 0) {
            v5 = 0;
        }

        ov101_021D4F18(v3, v2, v5, v4);
        ov101_021D4F40(v0->unk_0C, 7, 0x1, v4);

        if (v5 == 0) {
            Heap_Free(v0);
            SysTask_Done(param0);
        }
    }
}

SlotSymbol SlotMachine_GetReelSymbolAtOffset(SlotMachine *machine, SlotReel reel, int offset)
{
    int symbolIndex = (machine->reelSymbolIndices[reel] + offset) % 21;

    if (symbolIndex < 0) {
        symbolIndex = 21 + symbolIndex;
    }

    return sReelSymbolStrips[reel][symbolIndex];
}

SlotSymbol SlotMachine_GetVisibleReelSymbol(SlotMachine *machine, SlotReel reel, int rowOffset)
{
    int fractionalOffset = 0;

    if (machine->reelPositions[reel] % (FX32_ONE * 32)) {
        fractionalOffset--;
    }

    return SlotMachine_GetReelSymbolAtOffset(machine, reel, rowOffset + fractionalOffset);
}

static int ov101_021D55F8(u32 param0)
{
    u32 v0 = gSystem.pressedKeys & param0;

    if (v0 == param0) {
        return 2;
    }

    if (v0 & param0) {
        return 1;
    }

    return 0;
}

static SlotSymbol SlotMachine_GetSelectedSymbol(u32 outcomeFlags)
{
    if (outcomeFlags & (SLOT_OUTCOME_REPLAY | SLOT_OUTCOME_CLEFAIRY_REPLAY)) {
        return SLOT_SYMBOL_REPLAY;
    }

    if (outcomeFlags & (SLOT_OUTCOME_POKE_BALL | SLOT_OUTCOME_CLEFAIRY_POKE_BALL)) {
        return SLOT_SYMBOL_POKE_BALL;
    }

    if (outcomeFlags & (SLOT_OUTCOME_PIKACHU | SLOT_OUTCOME_CLEFAIRY_PIKACHU)) {
        return SLOT_SYMBOL_PIKACHU;
    }

    if (outcomeFlags & (SLOT_OUTCOME_MOON_STONE | SLOT_OUTCOME_CLEFAIRY_MOON_STONE)) {
        return SLOT_SYMBOL_MOON_STONE;
    }

    if (outcomeFlags & SLOT_OUTCOME_GALACTIC) {
        return SLOT_SYMBOL_GALACTIC;
    }

    if (outcomeFlags & SLOT_OUTCOME_SEVEN) {
        return SLOT_SYMBOL_SEVEN;
    }

    return SLOT_SYMBOL_NONE;
}

static SlotSymbol SlotMachine_CheckTopPayline(SlotMachine *machine)
{
    SlotSymbol left = SlotMachine_GetVisibleReelSymbol(machine, SLOT_REEL_LEFT, 1);
    SlotSymbol middle = SlotMachine_GetVisibleReelSymbol(machine, SLOT_REEL_MIDDLE, 1);
    SlotSymbol right = SlotMachine_GetVisibleReelSymbol(machine, SLOT_REEL_RIGHT, 1);

    if ((left == SLOT_SYMBOL_POKE_BALL) || ((left == middle) && (left == right))) {
        return left;
    }

    return SLOT_SYMBOL_NONE;
}

static SlotSymbol SlotMachine_CheckMiddlePayline(SlotMachine *machine)
{
    SlotSymbol left = SlotMachine_GetVisibleReelSymbol(machine, SLOT_REEL_LEFT, 2);
    SlotSymbol middle = SlotMachine_GetVisibleReelSymbol(machine, SLOT_REEL_MIDDLE, 2);
    SlotSymbol right = SlotMachine_GetVisibleReelSymbol(machine, SLOT_REEL_RIGHT, 2);

    if ((left == SLOT_SYMBOL_POKE_BALL) || ((left == middle) && (left == right))) {
        return left;
    }

    return SLOT_SYMBOL_NONE;
}

static SlotSymbol SlotMachine_CheckBottomPayline(SlotMachine *machine)
{
    SlotSymbol left = SlotMachine_GetVisibleReelSymbol(machine, SLOT_REEL_LEFT, 3);
    SlotSymbol middle = SlotMachine_GetVisibleReelSymbol(machine, SLOT_REEL_MIDDLE, 3);
    SlotSymbol right = SlotMachine_GetVisibleReelSymbol(machine, SLOT_REEL_RIGHT, 3);

    if ((left == SLOT_SYMBOL_POKE_BALL) || ((left == middle) && (left == right))) {
        return left;
    }

    return SLOT_SYMBOL_NONE;
}

static SlotSymbol SlotMachine_CheckDownDiagonal(SlotMachine *machine)
{
    SlotSymbol left = SlotMachine_GetVisibleReelSymbol(machine, SLOT_REEL_LEFT, 1);
    SlotSymbol middle = SlotMachine_GetVisibleReelSymbol(machine, SLOT_REEL_MIDDLE, 2);
    SlotSymbol right = SlotMachine_GetVisibleReelSymbol(machine, SLOT_REEL_RIGHT, 3);

    if ((left == SLOT_SYMBOL_POKE_BALL) || ((left == middle) && (left == right))) {
        return left;
    }

    return SLOT_SYMBOL_NONE;
}

static SlotSymbol SlotMachine_CheckUpDiagonal(SlotMachine *machine)
{
    SlotSymbol left = SlotMachine_GetVisibleReelSymbol(machine, SLOT_REEL_LEFT, 3);
    SlotSymbol middle = SlotMachine_GetVisibleReelSymbol(machine, SLOT_REEL_MIDDLE, 2);
    SlotSymbol right = SlotMachine_GetVisibleReelSymbol(machine, SLOT_REEL_RIGHT, 1);

    if ((left == SLOT_SYMBOL_POKE_BALL) || ((left == middle) && (left == right))) {
        return left;
    }

    return SLOT_SYMBOL_NONE;
}

static SlotSymbol SlotMachine_FindWinningLines(SlotMachine *machine, u32 outcomeFlags, u32 *winningLines)
{
    SlotSymbol lineSymbol;
    SlotSymbol winningSymbol;

    *winningLines = 0;

    winningSymbol = SLOT_SYMBOL_NONE;
    lineSymbol = SlotMachine_CheckTopPayline(machine);

    if (lineSymbol != SLOT_SYMBOL_NONE) {
        winningSymbol = lineSymbol;
        *winningLines |= (1 << 1);
    }

    lineSymbol = SlotMachine_CheckMiddlePayline(machine);

    if (lineSymbol != SLOT_SYMBOL_NONE) {
        winningSymbol = lineSymbol;
        *winningLines |= (1 << 0);
    }

    lineSymbol = SlotMachine_CheckBottomPayline(machine);

    if (lineSymbol != SLOT_SYMBOL_NONE) {
        winningSymbol = lineSymbol;
        *winningLines |= (1 << 2);
    }

    lineSymbol = SlotMachine_CheckDownDiagonal(machine);

    if (lineSymbol != SLOT_SYMBOL_NONE) {
        winningSymbol = lineSymbol;
        *winningLines |= (1 << 3);
    }

    lineSymbol = SlotMachine_CheckUpDiagonal(machine);

    if (lineSymbol != SLOT_SYMBOL_NONE) {
        winningSymbol = lineSymbol;
        *winningLines |= (1 << 4);
    }

    return winningSymbol;
}

static SlotSymbol SlotMachine_FindBonusReplay(SlotMachine *machine, u32 outcomeFlags, u32 *winningLines)
{
    SlotSymbol winningSymbol;

    *winningLines = 0;
    winningSymbol = SlotMachine_CheckMiddlePayline(machine);

    if (winningSymbol != SLOT_SYMBOL_NONE) {
        GF_ASSERT(winningSymbol == SLOT_SYMBOL_REPLAY);
        *winningLines |= (1 << 0);
    }

    return winningSymbol;
}

static SlotBall SlotMachine_GetBallForOutcome(u32 outcomeFlags)
{
    if (outcomeFlags & (SLOT_OUTCOME_REPLAY | SLOT_OUTCOME_CLEFAIRY_REPLAY)) {
        return SLOT_BALL_GREAT_BALL;
    }

    if (outcomeFlags & (SLOT_OUTCOME_POKE_BALL | SLOT_OUTCOME_CLEFAIRY_POKE_BALL)) {
        return SLOT_BALL_POKE_BALL;
    }

    if (outcomeFlags & (SLOT_OUTCOME_PIKACHU | SLOT_OUTCOME_CLEFAIRY_PIKACHU)) {
        return SLOT_BALL_ULTRA_BALL;
    }

    if (outcomeFlags & (SLOT_OUTCOME_MOON_STONE | SLOT_OUTCOME_CLEFAIRY_MOON_STONE)) {
        return SLOT_BALL_SAFARI_BALL;
    }

    GF_ASSERT(FALSE);
    return SLOT_BALL_PREMIER_BALL;
}

static void SlotMachine_ResetStopOrder(SlotMachine *machine)
{
    int i = 0;

    do {
        machine->reelStopButtons[i] = 0;
        i++;
    } while (i < SLOT_REEL_COUNT);
}

static void SlotMachine_RecordStopButton(SlotMachine *machine, u32 button)
{
    int stopIndex = 0;

    do {
        if (machine->reelStopButtons[stopIndex] == 0) {
            break;
        }

        stopIndex++;
    } while (stopIndex < SLOT_REEL_COUNT);

    GF_ASSERT(stopIndex < SLOT_REEL_COUNT);
    machine->reelStopButtons[stopIndex] = button;
}

static int SlotMachine_StoppedLeftToRight(SlotMachine *machine)
{
    int stopIndex = 0;
    u32 leftToRightButtons[SLOT_REEL_COUNT] = { PAD_BUTTON_Y, PAD_BUTTON_B, PAD_BUTTON_A };

    do {
        if ((machine->reelStopButtons[stopIndex] != 0) && (machine->reelStopButtons[stopIndex] != leftToRightButtons[stopIndex])) {
            return 0;
        }

        stopIndex++;
    } while (stopIndex < SLOT_REEL_COUNT);

    return 1;
}

static int SlotMachine_FollowedClefairyOrder(SlotMachine *machine)
{
    int stopIndex = 0;
    const UnkStruct_ov101_021D87A8 *requiredOrder = &Unk_ov101_021D87A8[machine->unk_34];

    do {
        if ((machine->reelStopButtons[stopIndex] != 0) && (machine->reelStopButtons[stopIndex] != requiredOrder->unk_00[stopIndex])) {
            return 0;
        }

        stopIndex++;
    } while (stopIndex < SLOT_REEL_COUNT);

    return 1;
}

static void ov101_021D58F4(SlotMachine *param0, SlotReel param1)
{
    const int *v0 = Unk_ov101_021D8740[param1];

    Bg_ChangeTilemapRectPalette(param0->unk_43C, 1, v0[0], v0[1], 3, 2, 6);
    Bg_ScheduleTilemapTransfer(param0->unk_43C, 1);
}

static void ov101_021D5938(SlotMachine *param0, SlotReel param1)
{
    const int *v0 = Unk_ov101_021D8740[param1];

    Bg_ChangeTilemapRectPalette(param0->unk_43C, 1, v0[0], v0[1], 3, 2, 5);
    Bg_ScheduleTilemapTransfer(param0->unk_43C, 1);
}

static u32 SlotMachine_CalculatePayout(SlotMachine *machine)
{
    int line;
    int payout;
    SlotSymbol winningSymbol = machine->winningSymbol;
    u32 winningLines = machine->winningLines;

    GF_ASSERT(winningSymbol != SLOT_SYMBOL_NONE);

    for (line = 0, payout = 0; line < UnkEnum_ov101_021D4F58_05; line++, winningLines >>= 1) {
        if (winningLines & 0x1) {
            payout += sNormalPayouts[winningSymbol];
        }
    }

    return payout;
}

static const UnkStruct_ov101_021D87A8 Unk_ov101_021D87A8[6] = {
    {
        { PAD_BUTTON_Y, PAD_BUTTON_B, PAD_BUTTON_A },
        { UnkEnum_ov101_021D679C_06, UnkEnum_ov101_021D679C_05, UnkEnum_ov101_021D679C_07 },
    },
    {
        { PAD_BUTTON_Y, PAD_BUTTON_A, PAD_BUTTON_B },
        { UnkEnum_ov101_021D679C_06, UnkEnum_ov101_021D679C_07, UnkEnum_ov101_021D679C_05 },
    },
    {
        { PAD_BUTTON_B, PAD_BUTTON_Y, PAD_BUTTON_A },
        { UnkEnum_ov101_021D679C_05, UnkEnum_ov101_021D679C_06, UnkEnum_ov101_021D679C_07 },
    },
    {
        { PAD_BUTTON_B, PAD_BUTTON_A, PAD_BUTTON_Y },
        { UnkEnum_ov101_021D679C_05, UnkEnum_ov101_021D679C_07, UnkEnum_ov101_021D679C_06 },
    },
    {
        { PAD_BUTTON_A, PAD_BUTTON_Y, PAD_BUTTON_B },
        { UnkEnum_ov101_021D679C_07, UnkEnum_ov101_021D679C_06, UnkEnum_ov101_021D679C_05 },
    },
    {
        { PAD_BUTTON_A, PAD_BUTTON_B, PAD_BUTTON_Y },
        { UnkEnum_ov101_021D679C_07, UnkEnum_ov101_021D679C_05, UnkEnum_ov101_021D679C_06 },
    },
};

static const int Unk_ov101_021D8740[3][2] = {
    { 0x7, 0x11 },
    { 0xf, 0x11 },
    { 0x16, 0x11 },
};
