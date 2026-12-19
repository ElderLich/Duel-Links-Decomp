#include "priority.hpp"

namespace steam_priority
{
static bool canBypassSelection(Effect* effect, EffectInput* input) noexcept
{
    switch (effect->cardID)
    {
    case 8381:
    case 8889:
    case 12811:
    case 13536:
        if (!monsterZoneCapacity(effect->player, 0))
            return false;
        return true;
    case 15309:
        if (!checkAlternateMove(effect, input))
            return false;
        return true;
    case 17032:
        if (!checkPayment(effect, input))
            return false;
        return true;
    default:
        return true;
    }
}

extern "C" int selectionCodeWithBypass(Effect* effect, EffectInput* input) noexcept
{
    if (bypassPayment(effect))
    {
        if (canBypassSelection(effect, input))
            return 2;
        return 0;
    }
    return ordinarySelectionCode(effect, input);
}
}
