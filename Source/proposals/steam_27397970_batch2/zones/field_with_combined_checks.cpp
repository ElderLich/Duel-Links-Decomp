#include "zones.hpp"

namespace steam_zones
{
extern "C" int fieldWithCombinedChecks(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x200470, 0, 0);
}
}
