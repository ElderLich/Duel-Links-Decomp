#include "fields.hpp"

namespace steam_fields
{
extern "C" int matchesListedFaceUpMonster(const Effect* effect, int player, int position) noexcept
{
    if (testField(effect, player, position, 0x80094, 0, 0))
    {
        if (searchMode(*effect))
            return isListedPosition(effect, player, position) != 0;
        return 1;
    }
    return 0;
}
}
