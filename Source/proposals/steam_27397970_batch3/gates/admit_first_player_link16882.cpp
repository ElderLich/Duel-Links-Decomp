#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitFirstPlayerLink16882(Effect* effect, EffectInput*) noexcept
{
    return hasAdmissionException(effect) || findPlayerLink(gateDuel->players[0], 16882) != nullptr;
}
}
