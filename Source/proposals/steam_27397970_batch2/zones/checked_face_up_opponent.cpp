#include "zones.hpp"

namespace steam_zones
{
extern "C" int checkedFaceUpOpponent(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x416, 0, 0);
}
}
