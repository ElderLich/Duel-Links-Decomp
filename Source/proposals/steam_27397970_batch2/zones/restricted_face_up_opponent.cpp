#include "zones.hpp"

namespace steam_zones
{
extern "C" int restrictedFaceUpOpponent(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x20416, 0, 0);
}
}
