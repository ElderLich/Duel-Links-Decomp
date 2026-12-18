#include "priority.hpp"

namespace steam_priority
{
extern "C" int selectionCodeWithBypass(Effect* effect, EffectInput* input) noexcept
{
    if (!bypassPayment(effect))
        return ordinarySelectionCode(effect);

    switch (effect->cardID)
    {
    case 8381:
    case 8889:
    case 12811:
    case 13536:
        return monsterZoneCapacity(effect->player, 0) ? 2 : 0;
    case 15309:
        return checkAlternateMove(effect) ? 2 : 0;
    case 17032:
        return checkPayment(effect, input) ? 2 : 0;
    default:
        return 2;
    }
}
}
