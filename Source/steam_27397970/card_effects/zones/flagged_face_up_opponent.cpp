#include "zones.hpp"

namespace steam_zones
{
extern "C" int flaggedFaceUpOpponent(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x800416, 0, 0);
}
}
