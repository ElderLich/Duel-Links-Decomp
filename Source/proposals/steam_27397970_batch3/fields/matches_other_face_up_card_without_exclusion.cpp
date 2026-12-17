#include "fields.hpp"

namespace steam_fields
{
extern "C" int matchesOtherFaceUpCardWithoutExclusion(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x40074, 0, 0)
        && !excludedFieldCard(player, position, promptState->count > 0);
}
}
