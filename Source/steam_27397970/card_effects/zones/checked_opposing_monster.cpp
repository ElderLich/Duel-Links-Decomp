#include "zones.hpp"

namespace steam_zones
{
extern "C" int checkedOpposingMonster(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x1412, 0, 0);
}
}
