#include "fields.hpp"

namespace steam_fields
{
extern "C" int matchesOwnSpellLinkedFromSource(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x4021, 0, 0)
        && linkedFromSource(player, position, effect->player, effect->position);
}
}
