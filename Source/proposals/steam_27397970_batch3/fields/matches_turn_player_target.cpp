#include "fields.hpp"

namespace steam_fields
{
extern "C" int matchesTurnPlayerTarget(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x814, 0, 0)
        && checkTurnPlayerTarget(fieldState->turnPlayer, player, position, -1, 3, 0);
}
}
