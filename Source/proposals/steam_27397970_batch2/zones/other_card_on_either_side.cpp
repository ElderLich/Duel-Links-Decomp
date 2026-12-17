#include "zones.hpp"

namespace steam_zones
{
extern "C" int otherCardOnEitherSide(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x41070, 0, 0);
}
}
