#include "steam_callbacks.hpp"

namespace steam_callbacks
{
extern "C" int hasEligibleHandCards(Effect* effect) noexcept
{
    if (bypassPayment(effect))
        return 1;

    int required = handRequirement(effect);
    if (required && effect->cardID == 15177 && hasHandMarker(effect->player, 13, 22409))
        required = 0;

    // Even a waived requirement still runs the count, excluding the source instance.
    const int player = (effect->player ^ sideFlag(*effect)) & 1;
    return countEligibleHand(player, instance(*effect), 0) >= required;
}
}
