#include "zones.hpp"

namespace steam_zones
{
extern "C" int opposingFieldWithSearchCheck(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x2872, 0, 0);
}
}
