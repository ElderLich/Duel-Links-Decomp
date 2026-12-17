#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitSourceLink19904(Effect* effect, EffectInput*) noexcept
{
    return hasAdmissionException(effect) || findPlayerLink(sourcePlayer(*effect), 19904) != nullptr;
}
}
