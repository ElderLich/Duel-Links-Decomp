#include "zones.hpp"

namespace steam_zones
{
extern "C" int faceUpOwnMonster(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x15, 0, 0);
}
}
