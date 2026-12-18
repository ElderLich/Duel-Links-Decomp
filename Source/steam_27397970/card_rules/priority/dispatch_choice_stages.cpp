#include "priority.hpp"

namespace steam_priority
{
extern "C" int dispatchChoiceStages(Effect* effect, EffectInput* input)
{
    const unsigned short cardID = effect->cardID;
    int first = 0;
    int last = 157;
    while (first < last)
    {
        const int middle = (first + last) / 2;
        if (choiceTable.rows[middle].cardID < cardID)
            first = middle + 1;
        else
            last = middle;
    }

    const auto& row = choiceTable.rows[first];
    if (row.cardID != cardID)
        return 1;

    const int stage = choiceState->payment.stage;
    if (stage == 0)
    {
        if (row.first(effect, input))
        {
            // The callback can change the active state and its current stage.
            const unsigned next = static_cast<unsigned>(choiceState->payment.stage) + 1u;
            choiceState->payment.stage = static_cast<int>(next);
            choiceState->detail = 0;
        }
    }
    else if (stage == 1 && row.second(effect, input))
    {
        choiceState->payment.stage = 0;
        choiceState->detail = 0;
        return 1;
    }
    return 0;
}
}
