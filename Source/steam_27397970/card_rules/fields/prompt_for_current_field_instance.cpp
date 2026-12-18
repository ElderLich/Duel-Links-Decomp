#include "fields.hpp"

namespace steam_fields
{
extern "C" int promptForCurrentFieldInstance(Effect* effect, EffectInput* input) noexcept
{
    if (effect->event == 2 || effect->position > 12)
        return 1;
    const auto& slot = fieldState->players[effect->player & 1].positions[effect->position];
    const int current = (slot.card.flags & 1) + 2 * (slot.card.flags >> 8);
    if (current != instance(*effect) || (slot.status & 0x400))
        return 1;
    return chooseMode(effect, input, 101);
}
}
