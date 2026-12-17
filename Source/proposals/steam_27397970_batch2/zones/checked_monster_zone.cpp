#include "zones.hpp"

namespace steam_zones
{
extern "C" int checkedMonsterZone(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x1410, 0, 0);
}
}
