#include "fields.hpp"

namespace steam_fields
{
extern "C" int promptForCurrentFieldInstance(Effect* effect, EffectInput* input) noexcept
{
    if (effect->event == 2)
        return 1;
    const unsigned position = effect->position;
    if (position > 12)
        return 1;
    const unsigned player = effect->player & 1;
    // On little-endian x64 the high flags byte supplies the position.
    static_assert(sizeof(SelectionCard::flags) == 2);
    const unsigned short word = fieldState->players[player].positions[position].card.flags;
    const auto* bytes = reinterpret_cast<const unsigned char*>(&fieldState->players[player].positions[position].card.flags);
    const int current = 2 * bytes[1] + (word & 1);
    if (current != instance(*effect) || (fieldState->players[player].positions[position].status & 0x400))
        return 1;
    return chooseMode(effect, input, 101);
}
}
