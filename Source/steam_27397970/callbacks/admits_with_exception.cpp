#include "steam_callbacks.hpp"

namespace steam_callbacks
{
extern "C" int admitsWithException(Effect* effect, EffectInput* input) noexcept
{
    if (!hasAdmissionException(effect))
        return checkCardCondition(effect, input) != 0;
    return 1;
}
}
