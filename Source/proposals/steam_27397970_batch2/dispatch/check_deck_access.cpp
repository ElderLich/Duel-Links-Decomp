#include "dispatch.hpp"

namespace steam_dispatch
{
extern "C" int checkDeckAccess(unsigned player) noexcept
{
    constexpr int deck = 15;
    return checkZoneAccess(player, deck, 0);
}
}
