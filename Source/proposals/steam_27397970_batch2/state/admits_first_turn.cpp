#include "state.hpp"

namespace steam_state
{
extern "C" int admitsFirstTurn(Effect* effect, EffectInput*) noexcept
{
    return hasAdmissionException(effect) || duelStatus->turnNumber == 1;
}
}
