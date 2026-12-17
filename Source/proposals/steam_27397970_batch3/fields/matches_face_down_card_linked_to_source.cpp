#include "fields.hpp"

namespace steam_fields
{
extern "C" int matchesFaceDownCardLinkedToSource(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x49, 0, 0)
        && attachmentToSource(player, position, effect->player, effect->position);
}
}
