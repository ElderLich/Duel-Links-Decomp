#include "fields.hpp"

namespace steam_fields
{
extern "C" int monsterWithExtraRestrictions(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x80410, 0, 0);
}
}
