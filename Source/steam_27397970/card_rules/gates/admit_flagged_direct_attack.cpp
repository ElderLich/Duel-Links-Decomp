#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitFlaggedDirectAttack(Effect* effect, EffectInput*) noexcept
{
    const bool allowed = (hasAdmissionException(effect) || opposingDirectAttack(*effect))
        && (gateDuel->players[gateBattle->player & 1].positions[gateBattle->position].status & 0x200);
    if (!allowed)
        return 0;
    return 1;
}
}
