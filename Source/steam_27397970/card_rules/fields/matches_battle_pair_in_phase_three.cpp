#include "fields.hpp"

namespace steam_fields
{
extern "C" int matchesBattlePairInPhaseThree(const Effect* effect, int player, int position) noexcept
{
    if (!testField(effect, player, position, 0x40014, 0, 0) || fieldState->phase != 3)
        return 0;
    if (player == battlePair->firstPlayer && position == battlePair->firstPosition)
        return 1;
    if (!battlePair->skipSecond && player == battlePair->secondPlayer
        && position == battlePair->secondPosition)
        return 1;
    return 0;
}
}
