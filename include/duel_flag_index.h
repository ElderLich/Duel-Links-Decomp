#pragma once

// These are the observed record flag selectors. The nonfixed enum spans 0 through 31.
enum FlagIndex
{
    flag13 = 13,
    flag15 = 15,
    flag16 = 16
};

static_assert(sizeof(FlagIndex) == 4);
static_assert(sizeof(unsigned) == 4 && ~0u == 0xffffffffu);
