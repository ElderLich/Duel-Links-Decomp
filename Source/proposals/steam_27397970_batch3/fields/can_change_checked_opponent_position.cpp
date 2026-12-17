#include "fields.hpp"

namespace steam_fields
{
extern "C" int canChangeCheckedOpponentPosition(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x416, 0, 0)
        && canChangeFieldPosition(effect->player, player, position, 0, 1);
}
}
