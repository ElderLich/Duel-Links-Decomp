#include "steam_callbacks.hpp"

namespace steam_callbacks
{
extern "C" int hasSpellTrapSpace(Effect* effect) noexcept
{
    const unsigned side = (effect->player ^ sideFlag(*effect)) & 1u;
    int required = 1;
    switch (effect->cardID)
    {
    case 20242:
    case 20424:
    case 21178:
    case 22998:
    case 23016:
        required = 2;
        break;
    }

    constexpr int firstSpellTrapZone = 7;
    int available;
    countOpenZones(side, firstSpellTrapZone, 0, 0, 0, 0, 0, &available);
    return available >= required;
}
}
