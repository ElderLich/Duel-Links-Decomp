#include "dispatch.hpp"

namespace steam_dispatch
{
extern "C" int checkFirstAdmissionPair(Effect* effect, EffectInput* input)
{
    const AdmissionPair* pair = findAdmissionPair(effect->cardID, 0);
    if (!pair || !pair->first(effect, input))
        return 0;
    return pair->second(effect, input);
}
}
