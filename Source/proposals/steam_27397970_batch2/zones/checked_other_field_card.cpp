#include "zones.hpp"

namespace steam_zones
{
extern "C" int checkedOtherFieldCard(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x41470, 0, 0);
}
}
