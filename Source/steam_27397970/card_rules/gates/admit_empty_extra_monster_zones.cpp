#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitEmptyExtraMonsterZones(Effect* effect, EffectInput*) noexcept
{
    if (hasAdmissionException(effect))
        return 1;
    const auto& player = sourcePlayer(*effect);
    return !activeSlot(player.positions[5]) && !activeSlot(player.positions[6]);
}
}
