#include "moves.hpp"

namespace steam_moves
{
extern "C" int zoneMaskFromEleven(int player) noexcept
{
    int available;
    countOpenZones(player, 11, 0, 0, 0, 0, 0, &available);
    return available;
}
}
