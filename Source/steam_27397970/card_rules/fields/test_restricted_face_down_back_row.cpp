#include "fields.hpp"

namespace steam_fields
{
extern "C" int testRestrictedFaceDownBackRow(const Effect* effect, int player, int position) noexcept
{
    switch (effect->cardID)
    {
    case 7153:
        if (recordedMode(*effect) != 2)
            break;
        // Apply the same restrictions as the two unconditional cases.
    case 15344:
    case 23325:
        if (position == 12 || (fieldState->players[player & 1].positions[position].flags & 0x400))
            return 0;
        break;
    }
    return testField(effect, player, position, 0x4a, 0, 0);
}
}
