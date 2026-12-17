#include "fields.hpp"

namespace steam_fields
{
extern "C" int matchesFaceUpOpponentAtLevelFour(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x1016, 0, 0)
        && resolveMonsterLevel(nullptr, player, position, 0) == 4;
}
}
