#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitFlaggedDirectAttack(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect) && !opposingDirectAttack(*effect))
        return 0;
    const auto& attacker = gateDuel->players[gateBattle->player & 1];
    return (attacker.positions[gateBattle->position].status & 0x200) != 0;
}
}
