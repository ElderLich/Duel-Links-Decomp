#include "zones.hpp"

namespace steam_zones
{
extern "C" int monsterWithCardTypeChecks(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x100410, 0, 0);
}
}
