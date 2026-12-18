#include "fields.hpp"

namespace steam_fields
{
extern "C" int matchesOpposingMonsterWithFlagFour(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x100412, 0, 0)
        && (fieldState->players[player & 1].positions[position].flags & 0x10) != 0;
}
}
