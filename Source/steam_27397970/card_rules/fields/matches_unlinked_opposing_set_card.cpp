#include "fields.hpp"

namespace steam_fields
{
extern "C" int matchesUnlinkedOpposingSetCard(const Effect* effect, int player, int position) noexcept
{
    if (testField(effect, player, position, 0x45a, 0, 0))
        return !attachmentToSource(player, position, effect->player, effect->position);
    return 0;
}
}
