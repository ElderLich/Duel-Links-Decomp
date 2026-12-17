#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitOpponentFlag21Set(Effect* effect, EffectInput*) noexcept
{
    return hasAdmissionException(effect) || (otherPlayer(*effect).flags & 0x200000) != 0;
}
}
