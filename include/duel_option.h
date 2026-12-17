#pragma once

struct ActivationContext;
struct OptionRow;

// Inferred widths from the two callback slots in a 72-byte option row.
using OptionPredicate = int (*)(
    const ActivationContext*, const ActivationContext*, int, unsigned int, unsigned int,
    unsigned short, unsigned int, int, unsigned short, int, int, int, const void*, const OptionRow*,
    unsigned int);

using OptionValue = int (*)(
    const ActivationContext*, const ActivationContext*, int, unsigned int, unsigned int,
    unsigned short, unsigned int, int, unsigned short, int, int, int, const void*, const OptionRow*,
    unsigned int, unsigned int, int, int);

struct OptionRow
{
    unsigned int key;
    unsigned char unknown[12];
    OptionPredicate predicate;
    unsigned char beforeValue[16];
    OptionValue value;
    unsigned char trailing[24];
};

static_assert(sizeof(OptionRow) == 72);
static_assert(__builtin_offsetof(OptionRow, predicate) == 16);
static_assert(__builtin_offsetof(OptionRow, value) == 40);
