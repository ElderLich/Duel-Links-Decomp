#include "fields.hpp"

namespace steam_fields
{
extern "C" int matchesFieldZoneWithTypeCheck(const Effect* effect, int player, int position) noexcept
{
    if (position == 12)
        return testField(effect, player, position, 0x100000, 0, 0) != 0;
    return 0;
}
}
