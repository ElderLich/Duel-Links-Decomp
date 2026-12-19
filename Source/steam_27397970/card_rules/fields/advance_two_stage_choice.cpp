#include "fields.hpp"

namespace steam_fields
{
extern "C" int advanceTwoStageChoice(Effect* effect, EffectInput* input) noexcept
{
    switch (promptState->stage)
    {
    case 0:
    {
        if ((effect->eventData & 0x200) && !chooseMode(effect, input, 281))
            return 0;
        auto& current = *promptState;
        ++current.stage;
        current.step = 0;
        return 0;
    }
    case 1:
        if ((effect->eventData & 0x80) && !continueChoice(effect, input))
            return 0;
        promptState->stage = 0;
        return 1;
    default:
        return 0;
    }
}
}
