#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitOwnFlag21Clear(Effect* effect, EffectInput*) noexcept
{
    return hasAdmissionException(effect) || (sourcePlayer(*effect).flags & 0x200000) == 0;
}
}
