#include "zones.hpp"

namespace steam_zones
{
extern "C" int relaxedOtherBackRowCard(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x40840, 0, 0);
}
}
