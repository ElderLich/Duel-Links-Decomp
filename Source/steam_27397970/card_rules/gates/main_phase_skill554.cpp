#include "gates.hpp"

namespace steam_gates
{
extern "C" int mainPhaseSkill554(int slot) noexcept
{
    const auto phase = gateDuel->phase;
    return (phase == 2 || phase == 4) && checkSkill554(slot) > 0;
}
}
