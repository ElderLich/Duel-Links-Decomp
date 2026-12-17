#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitOwnFlag15Clear(Effect* effect, EffectInput*) noexcept
{
    return hasAdmissionException(effect) || (sourcePlayer(*effect).flags & 0x8000) == 0;
}
}
