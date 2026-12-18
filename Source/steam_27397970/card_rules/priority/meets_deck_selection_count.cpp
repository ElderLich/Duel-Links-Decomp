#include "priority.hpp"

namespace steam_priority
{
extern "C" int meetsDeckSelectionCount(Effect* effect, EffectInput*) noexcept
{
    const unsigned player = (effect->player ^ sideFlag(*effect)) & 1u;
    if (!deckPermission())
        return 0;

    const unsigned short cardID = effect->cardID;
    int required = 1;
    switch (cardID)
    {
    case 7166:
        required = 4;
        break;
    case 8899:
    case 9412:
    case 9827:
    case 10975:
    case 23007:
    case 23837:
    case 23868:
        required = 2;
        break;
    case 14344:
        required = static_cast<int>(effect->eventData);
        if (!required)
            return 0;
        break;
    }

    const unsigned variant = selectionVariant(effect);
    return selectionReachesCount(effect, player, cardID, variant, required) != 0;
}
}
