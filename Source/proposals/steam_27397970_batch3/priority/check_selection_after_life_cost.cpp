#include "priority.hpp"

namespace steam_priority
{
extern "C" int checkSelectionAfterLifeCost(Effect* effect, EffectInput* input) noexcept
{
    const int cost = effect->unknown[2] ? 0 : lifeRequirement(effect, 0, nullptr);
    auto& player = lifeState->players[effect->player & 1];
    const unsigned key = *lifeMask;
    const unsigned original = player.encodedLife ^ key;
    if (cost && static_cast<int>(original) <= cost)
        return 0;

    // The engine clamps a negative 32-bit difference before testing the selection.
    const unsigned remaining = original - static_cast<unsigned>(cost);
    player.encodedLife = key ^ ((remaining & 0x80000000u) ? 0u : remaining);
    const int result = checkSelection(effect, input);

    // Both the active player and the encoding key can change during the test.
    lifeState->players[effect->player & 1].encodedLife = original ^ *lifeMask;
    return result;
}
}
