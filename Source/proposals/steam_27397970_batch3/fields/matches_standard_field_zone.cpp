#include "fields.hpp"

namespace steam_fields
{
extern "C" int matchesStandardFieldZone(const Effect* effect, int player, int position) noexcept
{
    return position == 12 && testField(effect, player, position, 0x1000, 0, 0);
}
}
