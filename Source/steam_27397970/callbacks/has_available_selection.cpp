#include "steam_callbacks.hpp"

namespace steam_callbacks
{
extern "C" int hasAvailableSelection(Effect* effect, EffectInput* input) noexcept
{
    // The side is fixed before admission, but the card ID is read after the variant check.
    const unsigned player = effect->player;
    const unsigned reverse = sideFlag(*effect);
    if (checkAdmission(effect, input))
    {
        const unsigned variant = selectionVariant(effect);
        const unsigned side = (player ^ reverse) & 1u;
        return findSelection(effect, side, effect->cardID, variant) != 0;
    }
    return 0;
}
}
