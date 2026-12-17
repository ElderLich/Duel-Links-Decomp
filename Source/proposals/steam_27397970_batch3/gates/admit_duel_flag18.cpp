#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitDuelFlag18(Effect* effect, EffectInput*) noexcept
{
    return hasAdmissionException(effect) || (gateDuel->flags & 0x40000) != 0;
}
}
