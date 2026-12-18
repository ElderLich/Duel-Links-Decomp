#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitOpponentFlag14Set(Effect* effect, EffectInput*) noexcept
{
    return hasAdmissionException(effect) || (otherPlayer(*effect).flags & 0x4000) != 0;
}
}
