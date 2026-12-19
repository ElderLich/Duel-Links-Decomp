#include "fields.hpp"

namespace steam_fields
{
extern "C" int matchesFaceDownMonsterForCard7933(const Effect* effect, int player, int position) noexcept
{
    if (!testField(effect, player, position, 0x419, 0, 0))
        return 0;
    if (effect->cardID != 7933)
        return 1;
    const int value = positionValue(nullptr, player, position, nullptr);
    if (!value)
        return 0;
    return value <= 7;
}
}
