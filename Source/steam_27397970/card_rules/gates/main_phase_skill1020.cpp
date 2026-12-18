#include "gates.hpp"

namespace steam_gates
{
extern "C" int mainPhaseSkill1020(int slot) noexcept
{
    const auto phase = gateDuel->phase;
    return (phase == 2 || phase == 4) && checkSkill1020(slot) > 0;
}
}
