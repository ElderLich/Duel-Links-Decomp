#include "fields.hpp"

namespace steam_fields
{
extern "C" int matchesFieldZoneWithTypeCheck(const Effect* effect, int player, int position) noexcept
{
    return position == 12 && testField(effect, player, position, 0x100000, 0, 0);
}
}
