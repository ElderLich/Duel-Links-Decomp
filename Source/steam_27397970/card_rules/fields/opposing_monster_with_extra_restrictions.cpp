#include "fields.hpp"

namespace steam_fields
{
extern "C" int opposingMonsterWithExtraRestrictions(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x80412, 0, 0);
}
}
