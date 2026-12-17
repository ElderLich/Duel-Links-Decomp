#include "zones.hpp"

namespace steam_zones
{
extern "C" int faceDownOpposingField(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x7a, 0, 0);
}
}
