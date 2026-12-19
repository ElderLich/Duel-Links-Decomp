#include "fields.hpp"

namespace steam_fields
{
extern "C" int matchesEventMonsterPosition(const Effect* effect, int player, int position) noexcept
{
    if (testField(effect, player, position, 0x10, 0, 0) && effect->event == 15)
    {
        const int eventPlayer = (effect->eventData >> 16) & 1;
        const int eventPosition = (effect->eventData >> 17) & 31;
        if (player == eventPlayer)
            return position == eventPosition;
    }
    return 0;
}
}
