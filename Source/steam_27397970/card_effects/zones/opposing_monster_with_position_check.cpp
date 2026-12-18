#include "zones.hpp"

namespace steam_zones
{
extern "C" int opposingMonsterWithPositionCheck(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x1092, 0, 0);
}
}
