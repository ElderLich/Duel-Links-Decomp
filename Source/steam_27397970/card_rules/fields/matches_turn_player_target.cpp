#include "fields.hpp"

namespace steam_fields
{
extern "C" int matchesTurnPlayerTarget(const Effect* effect, int player, int position) noexcept
{
    if (testField(effect, player, position, 0x814, 0, 0))
        return checkTurnPlayerTarget(fieldState->turnPlayer, player, position, -1, 3, 0) != 0;
    return 0;
}
}
