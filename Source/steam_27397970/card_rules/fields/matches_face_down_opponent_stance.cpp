#include "fields.hpp"

namespace steam_fields
{
extern "C" int matchesFaceDownOpponentStance(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x191a, 0, 0) != 0;
}
}
