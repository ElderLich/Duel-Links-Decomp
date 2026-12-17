#include "steam_callbacks.hpp"

namespace steam_callbacks
{
extern "C" int checkSourceFlags(const Effect* effect, const EffectInput*) noexcept
{
    const unsigned int index = instance(*effect) & 0x1ff;
    if (duelState->instances[index].cardID != effect->cardID)
        return 0;

    const auto& player = duelState->players[effect->player & 1];
    const auto& position = player.positions[effect->position];
    if ((position.flags & 0x40000000) == 0)
        return 0;
    return position.status & 1;
}
}
