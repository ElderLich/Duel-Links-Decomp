#include "zones.hpp"

namespace steam_zones
{
extern "C" int ownMonsterWithOverlayCheck(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x1000811, 0, 0);
}
}
