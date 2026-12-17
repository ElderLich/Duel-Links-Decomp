#include "zones.hpp"

namespace steam_zones
{
extern "C" int monsterOnEitherSide(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x1010, 0, 0);
}
}
