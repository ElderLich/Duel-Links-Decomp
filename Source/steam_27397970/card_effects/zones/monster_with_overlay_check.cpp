#include "zones.hpp"

namespace steam_zones
{
extern "C" int monsterWithOverlayCheck(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x1000810, 0, 0);
}
}
