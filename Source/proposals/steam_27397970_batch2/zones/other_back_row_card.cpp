#include "zones.hpp"

namespace steam_zones
{
extern "C" int otherBackRowCard(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x41040, 0, 0);
}
}
