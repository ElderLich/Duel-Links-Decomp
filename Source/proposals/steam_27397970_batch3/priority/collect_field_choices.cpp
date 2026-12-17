#include "priority.hpp"

namespace steam_priority
{
extern "C" int collectFieldChoices(Effect* effect, EffectInput*) noexcept
{
    const RegistryRow* row = findEffectRow(effect, nullptr);
    unsigned mask = ~0u;
    if (row && row->fieldTest)
    {
        ++choiceState->fieldDepth;
        mask = fieldChoiceMask(effect, row->fieldTest);
        --choiceState->fieldDepth;
    }

    for (unsigned pass = 0; pass < 2; ++pass)
    {
        const unsigned player = lifeState->turnPlayer ^ pass;
        const unsigned base = 16 * (player & 1u);
        for (int position = 0; position <= 12; ++position)
            if (mask & (1u << (base + position)))
                recordFieldChoice(effect, player, position, 0);
    }
    return 1;
}
}
