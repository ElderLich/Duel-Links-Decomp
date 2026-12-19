#include "duel_activation.h"

static_assert(__builtin_offsetof(ActivationContext, eventData) == 48);

extern "C" __declspec(dllexport) int acceptsOpponentEventSeven(
    const ActivationContext* effect, const ActivationContext*) noexcept
{
    if (effect->event != 7)
        return 0;
    const unsigned data = effect->eventData;
    const unsigned side = ((data ^ (data >> 8)) >> 9) & 1u;
    if (side != 1u - effect->player)
        return 0;

    // Compare the packed count directly. Unsigned subtraction excludes zero.
    switch (effect->cardID)
    {
    case 16369:
        return ((data & 0x3c000000u) - 1u) <= (3u << 26) - 1u;
    case 17029:
    case 20880:
        return ((data >> 21) & 31u) == 13;
    case 23261:
        return ((data & 0x3c000000u) - 1u) <= (8u << 26) - 1u;
    case 23774:
        return ((data & 0x3c000000u) - 1u) <= (4u << 26) - 1u;
    default:
        return 1;
    }
}
