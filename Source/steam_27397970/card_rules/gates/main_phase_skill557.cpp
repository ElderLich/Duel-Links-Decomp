#include "gates.hpp"

namespace steam_gates
{
extern "C" int mainPhaseSkill557(int slot) noexcept
{
    const auto phase = gateDuel->phase;
    return (phase == 2 || phase == 4) && checkSkill557(slot) > 0;
}
}
