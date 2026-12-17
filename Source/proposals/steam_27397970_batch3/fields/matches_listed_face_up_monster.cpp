#include "fields.hpp"

namespace steam_fields
{
extern "C" int matchesListedFaceUpMonster(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x80094, 0, 0)
        && (!searchMode(*effect) || isListedPosition(effect, player, position));
}
}
