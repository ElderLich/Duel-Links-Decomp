#include "moves.hpp"

namespace steam_moves
{
extern "C" int filteredBackRowMask(int player, int flags) noexcept
{
    int available;
    countOpenZones(player, 7, 0, 0, 0, 0, flags, &available);
    return available;
}
}
