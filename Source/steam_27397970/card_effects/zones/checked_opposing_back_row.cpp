#include "zones.hpp"

namespace steam_zones
{
extern "C" int checkedOpposingBackRow(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x1442, 0, 0);
}
}
