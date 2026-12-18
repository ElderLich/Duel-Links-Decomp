#include "zones.hpp"

namespace steam_zones
{
extern "C" int fieldCardWithInstanceCheck(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x40070, 0, 0);
}
}
