#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitWithoutLink20334(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
    {
        const bool present = findPlayerLink(sourcePlayer(*effect), 20334) != nullptr;
        if (present)
            return 0;
    }
    return 1;
}
}
