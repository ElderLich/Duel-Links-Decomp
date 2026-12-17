#include "steam_callbacks.hpp"

namespace steam_callbacks
{
extern "C" int checkSecondAdmissionRow(Effect* effect, EffectInput* input)
{
    const AdmissionRow* row = findAdmissionRow(effect->cardID, 1);
    if (!row || !row->first(effect, input) || !row->second(effect, input))
        return 0;

    // The third result can carry more than a yes or no answer.
    return row->third(effect, input);
}
}
