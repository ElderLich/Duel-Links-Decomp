#include "zones.hpp"

namespace steam_zones
{
extern "C" int standardFieldOnEitherSide(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x1070, 0, 0);
}
}
