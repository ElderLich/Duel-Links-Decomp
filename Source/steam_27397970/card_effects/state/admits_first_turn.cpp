#include "state.hpp"

namespace steam_state
{
extern "C" int admitsFirstTurn(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
        return duelStatus->turnNumber == 1;
    return 1;
}
}
