#include "zones.hpp"

namespace steam_zones
{
extern "C" int otherFieldWithSearchCheck(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x42070, 0, 0);
}
}
