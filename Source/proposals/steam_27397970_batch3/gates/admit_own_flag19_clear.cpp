#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitOwnFlag19Clear(Effect* effect, EffectInput*) noexcept
{
    return hasAdmissionException(effect) || (sourcePlayer(*effect).flags & 0x80000) == 0;
}
}
