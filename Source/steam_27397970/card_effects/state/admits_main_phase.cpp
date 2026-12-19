#include "state.hpp"

namespace steam_state
{
extern "C" int admitsMainPhase(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
    {
        const unsigned phase = duelStatus->phase;
        if (phase != 2)
            return phase == 4;
    }
    return 1;
}
}
