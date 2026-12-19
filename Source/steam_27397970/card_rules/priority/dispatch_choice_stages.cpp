#include "priority.hpp"

namespace steam_priority
{
using ChoiceRow = steam_dispatch::AdmissionPair;

// Steam computes a signed byte offset for an index in the 158-row table.
// The public layout fixes the stride at 24 and both callback field offsets.
static const ChoiceRow& choiceAt(int index) noexcept
{
    constexpr int stride = sizeof(ChoiceRow);
    const auto* bytes = reinterpret_cast<const unsigned char*>(&choiceTable);
    return *reinterpret_cast<const ChoiceRow*>(bytes + index * stride);
}

static const ChoiceRow* findChoice(unsigned short cardID) noexcept
{
    int last = 157;
    int first = 0;
    while (first < last)
    {
        const int middle = (first + last) >> 1;
        if (choiceAt(middle).cardID < cardID)
            first = middle + 1;
        else
            last = middle;
    }

    const auto& row = choiceAt(first);
    return row.cardID != cardID ? nullptr : &row;
}

extern "C" int dispatchChoiceStages(Effect* effect, EffectInput* input)
{
    const auto* row = findChoice(effect->cardID);
    if (row)
    {
        switch (choiceState->payment.stage)
        {
        case 0:
            if (row->first(effect, input))
            {
                // Both callbacks can replace the active choice state.
                auto& current = *choiceState;
                const unsigned next = static_cast<unsigned>(current.payment.stage) + 1u;
                current.payment.stage = static_cast<int>(next);
                current.detail = 0;
            }
            break;
        case 1:
            if (row->second(effect, input))
            {
                auto& current = *choiceState;
                current.payment.stage = 0;
                current.detail = 0;
                return 1;
            }
            break;
        }
        return 0;
    }
    return 1;
}
}
