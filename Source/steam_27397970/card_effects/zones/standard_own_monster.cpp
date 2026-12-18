#include "zones.hpp"

namespace steam_zones
{
extern "C" int standardOwnMonster(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x1011, 0, 0);
}
}
