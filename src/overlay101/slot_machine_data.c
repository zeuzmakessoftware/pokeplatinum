#include <nitro.h>
#include <string.h>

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
#include "overlay101/slot_outcome_chances.h"
#include "overlay101/struct_ov101_021D9784.h"
#include "overlay101/clefairy_profile_chance.h"
#include "overlay101/struct_ov101_021D9AE4.h"

#include "enums.h"

const SlotSymbol sReelSymbolStrips[3][21] = {
    {
        SLOT_SYMBOL_MOON_STONE,
        SLOT_SYMBOL_POKE_BALL,
        SLOT_SYMBOL_GALACTIC,
        SLOT_SYMBOL_SEVEN,
        SLOT_SYMBOL_REPLAY,
        SLOT_SYMBOL_PIKACHU,
        SLOT_SYMBOL_MOON_STONE,
        SLOT_SYMBOL_POKE_BALL,
        SLOT_SYMBOL_GALACTIC,
        SLOT_SYMBOL_REPLAY,
        SLOT_SYMBOL_PIKACHU,
        SLOT_SYMBOL_MOON_STONE,
        SLOT_SYMBOL_POKE_BALL,
        SLOT_SYMBOL_GALACTIC,
        SLOT_SYMBOL_REPLAY,
        SLOT_SYMBOL_PIKACHU,
        SLOT_SYMBOL_MOON_STONE,
        SLOT_SYMBOL_REPLAY,
        SLOT_SYMBOL_SEVEN,
        SLOT_SYMBOL_REPLAY,
        SLOT_SYMBOL_PIKACHU,
    },
    {
        SLOT_SYMBOL_POKE_BALL,
        SLOT_SYMBOL_SEVEN,
        SLOT_SYMBOL_GALACTIC,
        SLOT_SYMBOL_MOON_STONE,
        SLOT_SYMBOL_PIKACHU,
        SLOT_SYMBOL_REPLAY,
        SLOT_SYMBOL_POKE_BALL,
        SLOT_SYMBOL_SEVEN,
        SLOT_SYMBOL_MOON_STONE,
        SLOT_SYMBOL_PIKACHU,
        SLOT_SYMBOL_REPLAY,
        SLOT_SYMBOL_POKE_BALL,
        SLOT_SYMBOL_SEVEN,
        SLOT_SYMBOL_MOON_STONE,
        SLOT_SYMBOL_PIKACHU,
        SLOT_SYMBOL_REPLAY,
        SLOT_SYMBOL_POKE_BALL,
        SLOT_SYMBOL_GALACTIC,
        SLOT_SYMBOL_MOON_STONE,
        SLOT_SYMBOL_PIKACHU,
        SLOT_SYMBOL_REPLAY,
    },
    {
        SLOT_SYMBOL_PIKACHU,
        SLOT_SYMBOL_REPLAY,
        SLOT_SYMBOL_GALACTIC,
        SLOT_SYMBOL_SEVEN,
        SLOT_SYMBOL_REPLAY,
        SLOT_SYMBOL_MOON_STONE,
        SLOT_SYMBOL_PIKACHU,
        SLOT_SYMBOL_REPLAY,
        SLOT_SYMBOL_GALACTIC,
        SLOT_SYMBOL_POKE_BALL,
        SLOT_SYMBOL_MOON_STONE,
        SLOT_SYMBOL_PIKACHU,
        SLOT_SYMBOL_REPLAY,
        SLOT_SYMBOL_GALACTIC,
        SLOT_SYMBOL_POKE_BALL,
        SLOT_SYMBOL_MOON_STONE,
        SLOT_SYMBOL_PIKACHU,
        SLOT_SYMBOL_REPLAY,
        SLOT_SYMBOL_SEVEN,
        SLOT_SYMBOL_POKE_BALL,
        SLOT_SYMBOL_MOON_STONE,
    },
};

const int sNormalPayouts[SLOT_SYMBOL_NONE] = {
    [SLOT_SYMBOL_SEVEN] = 100,
    [SLOT_SYMBOL_GALACTIC] = 100,
    [SLOT_SYMBOL_REPLAY] = 0,
    [SLOT_SYMBOL_POKE_BALL] = 2,
    [SLOT_SYMBOL_PIKACHU] = 10,
    [SLOT_SYMBOL_MOON_STONE] = 15
};

const int sBonusPayouts[SLOT_SYMBOL_NONE] = {
    [SLOT_SYMBOL_SEVEN] = 100,
    [SLOT_SYMBOL_GALACTIC] = 100,
    [SLOT_SYMBOL_REPLAY] = 15,
    [SLOT_SYMBOL_POKE_BALL] = 2,
    [SLOT_SYMBOL_PIKACHU] = 10,
    [SLOT_SYMBOL_MOON_STONE] = 15
};

const u32 sRegularOutcomeChance[6] = {
    0x19,
    0x19,
    0x1E,
    0x1E,
    0x23,
    0x23
};

const SlotOutcomeChances sRegularOutcomeWeights[6] = {
    {
        { 0x1, 0x4 },
        { 0x2, 0xD },
        { 0x1, 0x27 },
        { 0x1, 0x27 },
    },
    {
        { 0x1, 0x4 },
        { 0x2, 0xD },
        { 0x1, 0x27 },
        { 0x1, 0x27 },
    },
    {
        { 0x2, 0x3 },
        { 0x4, 0xB },
        { 0x2, 0x26 },
        { 0x2, 0x26 },
    },
    {
        { 0x3, 0x2 },
        { 0x4, 0xB },
        { 0x2, 0x26 },
        { 0x2, 0x26 },
    },
    {
        { 0x4, 0x1 },
        { 0x6, 0x9 },
        { 0x3, 0x25 },
        { 0x3, 0x25 },
    },
    {
        { 0x4, 0x1 },
        { 0x6, 0x9 },
        { 0x3, 0x25 },
        { 0x3, 0x25 },
    },
};

const u32 sSpecificBallChance[6] = {
    0x50,
    0x50,
    0x50,
    0x50,
    0x50,
    0x46
};

const ClefairyProfileChance sClefairyProfileWeights[6][CLEFAIRY_PROFILE_COUNT] = {
    {
        { 0x5, CLEFAIRY_PROFILE_GALACTIC_LOW_REPEAT, CLEFAIRY_KIND_DITTO },
        { 0xA, CLEFAIRY_PROFILE_SEVEN_MEDIUM_REPEAT, CLEFAIRY_KIND_NORMAL },
        { 0xA, CLEFAIRY_PROFILE_GALACTIC_HIGH_REPEAT, CLEFAIRY_KIND_SHINY },
        { 0xA, CLEFAIRY_PROFILE_SEVEN_HIGH_REPEAT, CLEFAIRY_KIND_SHINY },
        { 0xF, CLEFAIRY_PROFILE_GALACTIC_MEDIUM_REPEAT, CLEFAIRY_KIND_NORMAL },
        { 0x32, CLEFAIRY_PROFILE_SEVEN_LOW_REPEAT, CLEFAIRY_KIND_DITTO },
    },
    {
        { 0x5, CLEFAIRY_PROFILE_GALACTIC_LOW_REPEAT, CLEFAIRY_KIND_DITTO },
        { 0xA, CLEFAIRY_PROFILE_SEVEN_MEDIUM_REPEAT, CLEFAIRY_KIND_NORMAL },
        { 0xA, CLEFAIRY_PROFILE_GALACTIC_HIGH_REPEAT, CLEFAIRY_KIND_SHINY },
        { 0xA, CLEFAIRY_PROFILE_SEVEN_HIGH_REPEAT, CLEFAIRY_KIND_SHINY },
        { 0xF, CLEFAIRY_PROFILE_GALACTIC_MEDIUM_REPEAT, CLEFAIRY_KIND_NORMAL },
        { 0x32, CLEFAIRY_PROFILE_SEVEN_LOW_REPEAT, CLEFAIRY_KIND_DITTO },
    },
    {
        { 0x5, CLEFAIRY_PROFILE_GALACTIC_LOW_REPEAT, CLEFAIRY_KIND_DITTO },
        { 0xF, CLEFAIRY_PROFILE_SEVEN_MEDIUM_REPEAT, CLEFAIRY_KIND_NORMAL },
        { 0xA, CLEFAIRY_PROFILE_GALACTIC_HIGH_REPEAT, CLEFAIRY_KIND_SHINY },
        { 0xF, CLEFAIRY_PROFILE_SEVEN_HIGH_REPEAT, CLEFAIRY_KIND_SHINY },
        { 0xF, CLEFAIRY_PROFILE_GALACTIC_MEDIUM_REPEAT, CLEFAIRY_KIND_NORMAL },
        { 0x28, CLEFAIRY_PROFILE_SEVEN_LOW_REPEAT, CLEFAIRY_KIND_DITTO },
    },
    {
        { 0x5, CLEFAIRY_PROFILE_GALACTIC_LOW_REPEAT, CLEFAIRY_KIND_DITTO },
        { 0xF, CLEFAIRY_PROFILE_SEVEN_MEDIUM_REPEAT, CLEFAIRY_KIND_NORMAL },
        { 0xF, CLEFAIRY_PROFILE_GALACTIC_HIGH_REPEAT, CLEFAIRY_KIND_SHINY },
        { 0xF, CLEFAIRY_PROFILE_SEVEN_HIGH_REPEAT, CLEFAIRY_KIND_SHINY },
        { 0xA, CLEFAIRY_PROFILE_GALACTIC_MEDIUM_REPEAT, CLEFAIRY_KIND_NORMAL },
        { 0x28, CLEFAIRY_PROFILE_SEVEN_LOW_REPEAT, CLEFAIRY_KIND_DITTO },
    },
    {
        { 0x5, CLEFAIRY_PROFILE_GALACTIC_LOW_REPEAT, CLEFAIRY_KIND_DITTO },
        { 0x14, CLEFAIRY_PROFILE_SEVEN_MEDIUM_REPEAT, CLEFAIRY_KIND_NORMAL },
        { 0xF, CLEFAIRY_PROFILE_GALACTIC_HIGH_REPEAT, CLEFAIRY_KIND_SHINY },
        { 0x14, CLEFAIRY_PROFILE_SEVEN_HIGH_REPEAT, CLEFAIRY_KIND_SHINY },
        { 0xA, CLEFAIRY_PROFILE_GALACTIC_MEDIUM_REPEAT, CLEFAIRY_KIND_NORMAL },
        { 0x1E, CLEFAIRY_PROFILE_SEVEN_LOW_REPEAT, CLEFAIRY_KIND_DITTO },
    },
    {
        { 0x5, CLEFAIRY_PROFILE_GALACTIC_LOW_REPEAT, CLEFAIRY_KIND_DITTO },
        { 0x14, CLEFAIRY_PROFILE_SEVEN_MEDIUM_REPEAT, CLEFAIRY_KIND_NORMAL },
        { 0xF, CLEFAIRY_PROFILE_GALACTIC_HIGH_REPEAT, CLEFAIRY_KIND_SHINY },
        { 0x14, CLEFAIRY_PROFILE_SEVEN_HIGH_REPEAT, CLEFAIRY_KIND_SHINY },
        { 0xA, CLEFAIRY_PROFILE_GALACTIC_MEDIUM_REPEAT, CLEFAIRY_KIND_NORMAL },
        { 0x1E, CLEFAIRY_PROFILE_SEVEN_LOW_REPEAT, CLEFAIRY_KIND_DITTO },
    },
};

const u32 sClefairyRepeatChance[CLEFAIRY_PROFILE_COUNT] = {
    0x32,
    0x46,
    0x5A,
    0x32,
    0x46,
    0x5A
};

const UnkStruct_ov101_021D9784 sClefairyAnimationWeights[6][CLEFAIRY_KIND_COUNT][UnkEnum_ov101_021D6764_03] = {
    {
        {
            { 0x5, UnkEnum_ov101_021D6764_02 },
            { 0x14, UnkEnum_ov101_021D6764_00 },
            { 0x4B, UnkEnum_ov101_021D6764_01 },
        },
        {
            { 0x14, UnkEnum_ov101_021D6764_02 },
            { 0x3C, UnkEnum_ov101_021D6764_00 },
            { 0x14, UnkEnum_ov101_021D6764_01 },
        },
        {
            { 0x4B, UnkEnum_ov101_021D6764_02 },
            { 0x14, UnkEnum_ov101_021D6764_00 },
            { 0x5, UnkEnum_ov101_021D6764_01 },
        },
    },
    {
        {
            { 0x5, UnkEnum_ov101_021D6764_02 },
            { 0x14, UnkEnum_ov101_021D6764_00 },
            { 0x4B, UnkEnum_ov101_021D6764_01 },
        },
        {
            { 0x14, UnkEnum_ov101_021D6764_02 },
            { 0x3C, UnkEnum_ov101_021D6764_00 },
            { 0x14, UnkEnum_ov101_021D6764_01 },
        },
        {
            { 0x4B, UnkEnum_ov101_021D6764_02 },
            { 0x14, UnkEnum_ov101_021D6764_00 },
            { 0x5, UnkEnum_ov101_021D6764_01 },
        },
    },
    {
        {
            { 0x5, UnkEnum_ov101_021D6764_02 },
            { 0x14, UnkEnum_ov101_021D6764_00 },
            { 0x4B, UnkEnum_ov101_021D6764_01 },
        },
        {
            { 0x14, UnkEnum_ov101_021D6764_02 },
            { 0x3C, UnkEnum_ov101_021D6764_00 },
            { 0x14, UnkEnum_ov101_021D6764_01 },
        },
        {
            { 0x4B, UnkEnum_ov101_021D6764_02 },
            { 0x14, UnkEnum_ov101_021D6764_00 },
            { 0x5, UnkEnum_ov101_021D6764_01 },
        },
    },
    {
        {
            { 0x5, UnkEnum_ov101_021D6764_02 },
            { 0x14, UnkEnum_ov101_021D6764_00 },
            { 0x4B, UnkEnum_ov101_021D6764_01 },
        },
        {
            { 0x14, UnkEnum_ov101_021D6764_02 },
            { 0x3C, UnkEnum_ov101_021D6764_00 },
            { 0x14, UnkEnum_ov101_021D6764_01 },
        },
        {
            { 0x4B, UnkEnum_ov101_021D6764_02 },
            { 0x14, UnkEnum_ov101_021D6764_00 },
            { 0x5, UnkEnum_ov101_021D6764_01 },
        },
    },
    {
        {
            { 0x5, UnkEnum_ov101_021D6764_02 },
            { 0x14, UnkEnum_ov101_021D6764_00 },
            { 0x4B, UnkEnum_ov101_021D6764_01 },
        },
        {
            { 0x14, UnkEnum_ov101_021D6764_02 },
            { 0x3C, UnkEnum_ov101_021D6764_00 },
            { 0x14, UnkEnum_ov101_021D6764_01 },
        },
        {
            { 0x4B, UnkEnum_ov101_021D6764_02 },
            { 0x14, UnkEnum_ov101_021D6764_00 },
            { 0x5, UnkEnum_ov101_021D6764_01 },
        },
    },
    {
        {
            { 0x5, UnkEnum_ov101_021D6764_02 },
            { 0x14, UnkEnum_ov101_021D6764_00 },
            { 0x4B, UnkEnum_ov101_021D6764_01 },
        },
        {
            { 0x14, UnkEnum_ov101_021D6764_02 },
            { 0x3C, UnkEnum_ov101_021D6764_00 },
            { 0x14, UnkEnum_ov101_021D6764_01 },
        },
        {
            { 0x4B, UnkEnum_ov101_021D6764_02 },
            { 0x14, UnkEnum_ov101_021D6764_00 },
            { 0x5, UnkEnum_ov101_021D6764_01 },
        },
    },
};

const u32 sClefairyMinorOutcomeChance[6] = {
    0x19,
    0x19,
    0x1E,
    0x1E,
    0x23,
    0x23
};

const u32 sClefairyMinorOutcomeWeights[6][4] = {
    { 0x5, 0xF, 0x1E, 0x32 },
    { 0x5, 0xF, 0x1E, 0x32 },
    { 0x5, 0xF, 0x1E, 0x32 },
    { 0x5, 0xF, 0x1E, 0x32 },
    { 0x5, 0xF, 0x1E, 0x32 },
    { 0x5, 0xF, 0x1E, 0x32 }
};

const u32 sWhiteMoonChance[6] = {
    0x1,
    0x1,
    0x3,
    0x3,
    0x5,
    0x5
};

const u32 sRedMoonChance[6] = {
    0x3,
    0x3,
    0x5,
    0x5,
    0x7,
    0x7
};

const u32 sRepeatChanceDecayWeights[6][2] = {
    { 0x19, 0x14 },
    { 0x14, 0xF },
    { 0xF, 0xF },
    { 0xF, 0xF },
    { 0xA, 0xF },
    { 0x5, 0xA }
};

const UnkStruct_ov101_021D9AE4 sBonusTransitionWeights[6][UnkEnum_ov101_021D9AE4_09] = {
    {
        { UnkEnum_ov101_021D9AE4_08, 0xA, 0xA, 0x50 },
        { UnkEnum_ov101_021D9AE4_07, 0xA, 0x1E, 0x3C },
        { UnkEnum_ov101_021D9AE4_06, 0xA, 0x28, 0x32 },
        { UnkEnum_ov101_021D9AE4_05, 0x14, 0x32, 0x1E },
        { UnkEnum_ov101_021D9AE4_04, 0x1E, 0x32, 0x14 },
        { UnkEnum_ov101_021D9AE4_03, 0x32, 0x28, 0xA },
        { UnkEnum_ov101_021D9AE4_02, 0x3C, 0x1E, 0xA },
        { UnkEnum_ov101_021D9AE4_01, 0x50, 0xA, 0xA },
        { UnkEnum_ov101_021D9AE4_00, 0x5A, 0x5, 0x5 },
    },
    {
        { UnkEnum_ov101_021D9AE4_08, 0xA, 0xA, 0x50 },
        { UnkEnum_ov101_021D9AE4_07, 0xA, 0x1E, 0x3C },
        { UnkEnum_ov101_021D9AE4_06, 0xA, 0x28, 0x32 },
        { UnkEnum_ov101_021D9AE4_05, 0x14, 0x32, 0x1E },
        { UnkEnum_ov101_021D9AE4_04, 0x1E, 0x32, 0x14 },
        { UnkEnum_ov101_021D9AE4_03, 0x32, 0x28, 0xA },
        { UnkEnum_ov101_021D9AE4_02, 0x3C, 0x1E, 0xA },
        { UnkEnum_ov101_021D9AE4_01, 0x50, 0xA, 0xA },
        { UnkEnum_ov101_021D9AE4_00, 0x5A, 0x5, 0x5 },
    },
    {
        { UnkEnum_ov101_021D9AE4_08, 0xA, 0xA, 0x50 },
        { UnkEnum_ov101_021D9AE4_07, 0xA, 0x1E, 0x3C },
        { UnkEnum_ov101_021D9AE4_06, 0xA, 0x28, 0x32 },
        { UnkEnum_ov101_021D9AE4_05, 0x14, 0x32, 0x1E },
        { UnkEnum_ov101_021D9AE4_04, 0x1E, 0x32, 0x14 },
        { UnkEnum_ov101_021D9AE4_03, 0x32, 0x28, 0xA },
        { UnkEnum_ov101_021D9AE4_02, 0x3C, 0x1E, 0xA },
        { UnkEnum_ov101_021D9AE4_01, 0x50, 0xA, 0xA },
        { UnkEnum_ov101_021D9AE4_00, 0x5A, 0x5, 0x5 },
    },
    {
        { UnkEnum_ov101_021D9AE4_08, 0xA, 0xA, 0x50 },
        { UnkEnum_ov101_021D9AE4_07, 0xA, 0x1E, 0x3C },
        { UnkEnum_ov101_021D9AE4_06, 0xA, 0x28, 0x32 },
        { UnkEnum_ov101_021D9AE4_05, 0x14, 0x32, 0x1E },
        { UnkEnum_ov101_021D9AE4_04, 0x1E, 0x32, 0x14 },
        { UnkEnum_ov101_021D9AE4_03, 0x32, 0x28, 0xA },
        { UnkEnum_ov101_021D9AE4_02, 0x3C, 0x1E, 0xA },
        { UnkEnum_ov101_021D9AE4_01, 0x50, 0xA, 0xA },
        { UnkEnum_ov101_021D9AE4_00, 0x5A, 0x5, 0x5 },
    },
    {
        { UnkEnum_ov101_021D9AE4_08, 0xA, 0xA, 0x50 },
        { UnkEnum_ov101_021D9AE4_07, 0xA, 0x1E, 0x3C },
        { UnkEnum_ov101_021D9AE4_06, 0xA, 0x28, 0x32 },
        { UnkEnum_ov101_021D9AE4_05, 0x14, 0x32, 0x1E },
        { UnkEnum_ov101_021D9AE4_04, 0x1E, 0x32, 0x14 },
        { UnkEnum_ov101_021D9AE4_03, 0x32, 0x28, 0xA },
        { UnkEnum_ov101_021D9AE4_02, 0x3C, 0x1E, 0xA },
        { UnkEnum_ov101_021D9AE4_01, 0x50, 0xA, 0xA },
        { UnkEnum_ov101_021D9AE4_00, 0x5A, 0x5, 0x5 },
    },
    {
        { UnkEnum_ov101_021D9AE4_08, 0xA, 0xA, 0x50 },
        { UnkEnum_ov101_021D9AE4_07, 0xA, 0x1E, 0x3C },
        { UnkEnum_ov101_021D9AE4_06, 0xA, 0x28, 0x32 },
        { UnkEnum_ov101_021D9AE4_05, 0x14, 0x32, 0x1E },
        { UnkEnum_ov101_021D9AE4_04, 0x1E, 0x32, 0x14 },
        { UnkEnum_ov101_021D9AE4_03, 0x32, 0x28, 0xA },
        { UnkEnum_ov101_021D9AE4_02, 0x3C, 0x1E, 0xA },
        { UnkEnum_ov101_021D9AE4_01, 0x50, 0xA, 0xA },
        { UnkEnum_ov101_021D9AE4_00, 0x5A, 0x5, 0x5 },
    },
};
