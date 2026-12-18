#include "fields.hpp"

namespace steam_fields
{
extern "C" int testRestrictedFaceDownBackRow(const Effect* effect, int player, int position) noexcept
{
    if (effect->cardID == 15344 || effect->cardID == 23325
        || (effect->cardID == 7153 && recordedMode(*effect) == 2))
    {
        if (position == 12 || (fieldState->players[player & 1].positions[position].flags & 0x400))
            return 0;
    }
    return testField(effect, player, position, 0x4a, 0, 0);
}
}
