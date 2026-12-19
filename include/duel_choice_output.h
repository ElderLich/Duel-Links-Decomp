#pragma once
#include "duel_activation.h"

// Only the written words of the second argument are identified.
struct ChoiceOutput
{
    unsigned short prefix[13];
    unsigned short active;
    unsigned short state;
    unsigned short reserved;
    unsigned short choice;
};

static_assert(__builtin_offsetof(ChoiceOutput, active) == 26);
static_assert(__builtin_offsetof(ChoiceOutput, state) == 28);
static_assert(__builtin_offsetof(ChoiceOutput, choice) == 32);
static_assert(__builtin_offsetof(ActivationContext, choice) == 38);

