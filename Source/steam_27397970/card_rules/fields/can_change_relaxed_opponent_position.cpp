#include "fields.hpp"

namespace steam_fields
{
extern "C" int canChangeRelaxedOpponentPosition(const Effect* effect, int player, int position) noexcept
{
    if (testField(effect, player, position, 0x816, 0, 0))
        return canChangeFieldPosition(effect->player, player, position, 0, 1) != 0;
    return 0;
}
}
