#include "steam_callbacks.hpp"

namespace steam_callbacks
{
extern "C" int checkSecondAdmissionRow(Effect* effect, EffectInput* input)
{
    const AdmissionRow* row = findAdmissionRow(effect->cardID, 1);
    if (row)
        return row->evaluate(effect, input);
    return 0;
}
}
