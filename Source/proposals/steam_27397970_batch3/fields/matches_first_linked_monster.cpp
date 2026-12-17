#include "fields.hpp"

namespace steam_fields
{
extern "C" int matchesFirstLinkedMonster(const Effect* effect, int player, int position) noexcept
{
    if (!testField(effect, player, position, 0x80094, 0, 0))
        return 0;
    const auto link = findLinkedPosition(effect->player, effect->position);
    return link != 0xffff && player == (link & 0xff) && position == (link >> 8);
}
}
