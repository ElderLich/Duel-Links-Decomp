#include "fields.hpp"

namespace steam_fields
{
extern "C" int matchesFaceUpOpponentWithoutExclusion(const Effect* effect, int player, int position) noexcept
{
    if (testField(effect, player, position, 0x76, 0, 0))
        return !excludedFieldCard(player, position, promptState->count > 0);
    return 0;
}
}
