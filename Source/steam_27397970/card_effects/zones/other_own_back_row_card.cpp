#include "zones.hpp"

namespace steam_zones
{
extern "C" int otherOwnBackRowCard(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x41041, 0, 0);
}
}
