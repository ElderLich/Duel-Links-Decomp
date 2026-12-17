#include "moves.hpp"

namespace steam_moves
{
extern "C" int sourcePlayerLacksCard7088(const Effect* effect) noexcept
{
    return queryFieldCard(effect->player, 7088, effect->player, 18, -1, 0, 0, 0) == 0;
}
}
