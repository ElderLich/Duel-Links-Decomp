#include "moves.hpp"

namespace steam_moves
{
extern "C" int sourcePlayerHasCard4095(const Effect* effect) noexcept
{
    return queryFieldCard(effect->player, 4095, effect->player, 18, -1, 0, 0, 0) > 0;
}
}
