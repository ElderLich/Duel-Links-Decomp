#include "fields.hpp"

namespace steam_fields
{
extern "C" int matchesSourceAttachmentOfTypeFour(const Effect* effect, int player, int position) noexcept
{
    if (testField(effect, player, position, 0x1010, 0, 0))
    {
        const auto& slot = fieldState->players[player & 1].positions[position];
        return findAttachment(slot.attachment, effect->cardID, 4) != nullptr;
    }
    return 0;
}
}
