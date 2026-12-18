#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitOwnFlag4Set(Effect* effect, EffectInput*) noexcept
{
    return hasAdmissionException(effect) || (sourcePlayer(*effect).flags & 0x10) != 0;
}
}
