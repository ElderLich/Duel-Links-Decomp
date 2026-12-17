#include "gates.hpp"

namespace steam_gates
{
extern "C" int mainPhaseSkill492(int slot) noexcept
{
    const auto phase = gateDuel->phase;
    return (phase == 2 || phase == 4) && checkSkill492(slot) > 0;
}
}
