#include "fields.hpp"

namespace steam_fields
{
extern "C" int matchesStandardFieldZone(const Effect* effect, int player, int position) noexcept
{
    if (position == 12)
        return testField(effect, player, position, 0x1000, 0, 0) != 0;
    return 0;
}
}
