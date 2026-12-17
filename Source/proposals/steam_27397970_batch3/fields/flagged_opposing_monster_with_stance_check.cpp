#include "fields.hpp"

namespace steam_fields
{
extern "C" int flaggedOpposingMonsterWithStanceCheck(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x880496, 0, 0);
}
}
