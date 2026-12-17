#include "fields.hpp"

namespace steam_fields
{
extern "C" int matchesOwnMonsterOutsideSecondBattleSlot(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x411, 0, 0)
        && (battlePair->secondPlayer != player || battlePair->secondPosition != position);
}
}
