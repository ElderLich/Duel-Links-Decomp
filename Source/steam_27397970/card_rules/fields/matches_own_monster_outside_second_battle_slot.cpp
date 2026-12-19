#include "fields.hpp"

namespace steam_fields
{
extern "C" int matchesOwnMonsterOutsideSecondBattleSlot(const Effect* effect, int player, int position) noexcept
{
    if (testField(effect, player, position, 0x411, 0, 0))
    {
        if (battlePair->secondPlayer == player)
            return battlePair->secondPosition != position;
        return 1;
    }
    return 0;
}
}
