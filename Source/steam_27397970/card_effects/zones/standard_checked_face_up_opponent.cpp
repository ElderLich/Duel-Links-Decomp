#include "zones.hpp"

namespace steam_zones
{
extern "C" int standardCheckedFaceUpOpponent(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x1416, 0, 0);
}
}
