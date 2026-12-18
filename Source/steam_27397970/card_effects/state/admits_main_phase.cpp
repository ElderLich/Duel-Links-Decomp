#include "state.hpp"

namespace steam_state
{
extern "C" int admitsMainPhase(Effect* effect, EffectInput*) noexcept
{
    if (hasAdmissionException(effect))
        return 1;
    const unsigned phase = duelStatus->phase;
    return phase == 2 || phase == 4;
}
}
