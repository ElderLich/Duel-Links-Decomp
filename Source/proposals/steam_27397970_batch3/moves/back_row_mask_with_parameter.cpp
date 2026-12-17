#include "moves.hpp"

namespace steam_moves
{
extern "C" int backRowMaskWithParameter(int player, int parameter, int flags) noexcept
{
    int available;
    countOpenZones(player, 7, 0, parameter, 0, 0, flags, &available);
    return available;
}
}
