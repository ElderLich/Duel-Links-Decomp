#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitSourceLink19904(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
    {
        const bool present = findPlayerLink(sourcePlayer(*effect), 19904) != nullptr;
        if (!present)
            return 0;
    }
    return 1;
}
}
