#include "duel_activation.h"

struct OptionRow;

// The value callback uses the first descriptor's word at byte offset 22.
extern "C" __declspec(dllexport) int nextValue(
    const ActivationContext* state, const ActivationContext*, int, unsigned int, unsigned int,
    unsigned short, unsigned int, int, unsigned short, int, int, int, const void*, const OptionRow*,
    unsigned int, unsigned int, int, int) noexcept
{
    return state->unknown[7] + 1;
}
