#include "steam_callbacks.hpp"

namespace steam_callbacks
{
extern "C" int hasRequiredDeckCards(Effect* effect) noexcept
{
    // The effect chooses the side before the count is evaluated.
    const int player = (effect->player ^ sideFlag(*effect)) & 1;
    const unsigned int required = deckRequirement(effect);
    if (!required || duelState->players[player].deckCount < required)
        return 0;

    return deckPermission() != 0;
}
}
