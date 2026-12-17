#pragma once

struct SideRecord
{
    unsigned char unknown[8];
    int position;
    unsigned char gap[36];
    int value;
    unsigned char remaining[56];
};

struct PositionContext
{
    unsigned int flags;
    unsigned char unknown[4];
    unsigned int selectedPositions;
    SideRecord sides[2];
};

static_assert(sizeof(SideRecord) == 108);
static_assert(sizeof(PositionContext) == 228);
static_assert(__builtin_offsetof(PositionContext, sides) == 12);
static_assert(__builtin_offsetof(SideRecord, position) == 8);
static_assert(__builtin_offsetof(SideRecord, value) == 48);
