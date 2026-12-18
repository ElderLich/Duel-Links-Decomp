#include "zones.hpp"

namespace steam_zones
{
extern "C" int opposingFieldWithExtraCheck(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x472, 0, 0);
}
}
