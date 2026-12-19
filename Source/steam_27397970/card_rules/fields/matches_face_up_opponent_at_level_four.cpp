#include "fields.hpp"

namespace steam_fields
{
extern "C" int matchesFaceUpOpponentAtLevelFour(const Effect* effect, int player, int position) noexcept
{
    if (testField(effect, player, position, 0x1016, 0, 0))
        return resolveMonsterLevel(nullptr, player, position, 0) == 4;
    return 0;
}
}
