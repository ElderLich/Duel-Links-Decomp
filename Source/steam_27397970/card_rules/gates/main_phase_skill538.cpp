#include "gates.hpp"

namespace steam_gates
{
extern "C" int mainPhaseSkill538(int slot) noexcept
{
    const auto phase = gateDuel->phase;
    return (phase == 2 || phase == 4) && checkSkill538(slot) > 0;
}
}
