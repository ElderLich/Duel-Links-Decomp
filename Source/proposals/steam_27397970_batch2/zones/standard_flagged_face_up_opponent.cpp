#include "zones.hpp"

namespace steam_zones
{
extern "C" int standardFlaggedFaceUpOpponent(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x801416, 0, 0);
}
}
