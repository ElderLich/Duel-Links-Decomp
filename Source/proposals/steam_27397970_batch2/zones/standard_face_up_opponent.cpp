#include "zones.hpp"

namespace steam_zones
{
extern "C" int standardFaceUpOpponent(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x1016, 0, 0);
}
}
