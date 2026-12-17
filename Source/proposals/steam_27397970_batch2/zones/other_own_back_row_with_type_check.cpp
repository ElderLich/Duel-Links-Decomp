#include "zones.hpp"

namespace steam_zones
{
extern "C" int otherOwnBackRowWithTypeCheck(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x44041, 0, 0);
}
}
