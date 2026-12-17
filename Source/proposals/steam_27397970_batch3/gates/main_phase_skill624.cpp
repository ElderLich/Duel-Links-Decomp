#include "gates.hpp"

namespace steam_gates
{
extern "C" int mainPhaseSkill624(int slot) noexcept
{
    const auto phase = gateDuel->phase;
    return (phase == 2 || phase == 4) && checkSkill624(slot) > 0;
}
}
