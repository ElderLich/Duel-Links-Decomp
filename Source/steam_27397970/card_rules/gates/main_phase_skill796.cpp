#include "gates.hpp"

namespace steam_gates
{
extern "C" int mainPhaseSkill796(int slot) noexcept
{
    const auto phase = gateDuel->phase;
    return (phase == 2 || phase == 4) && checkSkill796(slot) > 0;
}
}
