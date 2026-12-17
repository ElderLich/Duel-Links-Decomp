#include "fields.hpp"

namespace steam_fields
{
extern "C" int matchesRestrictedOpposingMonster(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x80012, 0, 0) != 0;
}
}
