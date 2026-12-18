#include "gates.hpp"

namespace steam_gates
{
extern "C" int mainPhaseSkill393And520(int slot) noexcept
{
    const auto phase = gateDuel->phase;
    return (phase == 2 || phase == 4) && checkSkill393And520(slot) > 0;
}
}
