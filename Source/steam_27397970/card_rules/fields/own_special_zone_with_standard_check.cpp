#include "fields.hpp"

namespace steam_fields
{
extern "C" int ownSpecialZoneWithStandardCheck(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x1061, 0, 0);
}
}
