#include "fields.hpp"

namespace steam_fields
{
extern "C" int canChangeFaceUpOpponentPosition(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x16, 0, 0)
        && canChangeFieldPosition(effect->player, player, position, 0, 1);
}
}
