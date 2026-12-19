#include "fields.hpp"

namespace steam_fields
{
extern "C" int matchesOwnSpellLinkedFromSource(const Effect* effect, int player, int position) noexcept
{
    if (testField(effect, player, position, 0x4021, 0, 0))
        return linkedFromSource(player, position, effect->player, effect->position) != 0;
    return 0;
}
}
