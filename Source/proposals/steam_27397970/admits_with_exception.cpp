#include "steam_callbacks.hpp"

namespace steam_callbacks
{
extern "C" int admitsWithException(Effect* effect, EffectInput* input) noexcept
{
    return hasAdmissionException(effect) || checkCardCondition(effect, input);
}
}
