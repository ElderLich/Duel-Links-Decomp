#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitOwnFlag30Clear(Effect* effect, EffectInput*) noexcept
{
    return hasAdmissionException(effect) || (sourcePlayer(*effect).flags & 0x40000000) == 0;
}
}
