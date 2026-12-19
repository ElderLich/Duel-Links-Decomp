#include "priority.hpp"

namespace steam_priority
{
extern "C" int checkSelectionAfterLifeCost(Effect* effect, EffectInput* input) noexcept
{
    const int cost = effect->unknown[2] ? 0 : lifeRequirement(effect, 0, nullptr);
    if (cost)
    {
        const unsigned encoded = lifeState->players[effect->player & 1].encodedLife;
        if (static_cast<int>(encoded ^ static_cast<unsigned short>(*lifeMask)) <= cost)
            return 0;
    }

    // The mask is reduced to its low word. Evaluate the selection with the temporary life total.
    const unsigned key = *lifeMask & 65535;
    auto& player = lifeState->players[effect->player & 1];
    const unsigned original = player.encodedLife ^ key;
    unsigned remaining = original - static_cast<unsigned>(cost);
    if (static_cast<int>(remaining) < 0)
        remaining = 0;
    player.encodedLife = key ^ remaining;
    const int result = checkSelection(effect, input);
    // Both the side and the mask may have changed during selection.
    lifeState->players[effect->player & 1].encodedLife = original ^ static_cast<unsigned short>(*lifeMask);
    return result;
}
}
