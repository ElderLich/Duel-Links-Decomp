#include "steam_callbacks.hpp"

namespace steam_callbacks
{
extern "C" int checkSourceFlags(const Effect* effect, const EffectInput*) noexcept
{
    const unsigned int index = instance(*effect) & 0x1ff;
    if (duelState->instances[index].cardID != effect->cardID)
        return 0;

    const unsigned player = effect->player & 1;
    const unsigned slot = effect->position;
    if (!(duelState->players[player].positions[slot].flags & 0x40000000))
        return 0;
    return duelState->players[player].positions[slot].status & 1;
}
}
