#include "gates.hpp"

namespace steam_gates
{
extern "C" int mainPhaseSkill1145(int slot) noexcept
{
    const auto phase = gateDuel->phase;
    return (phase == 2 || phase == 4) && checkSkill1145(slot) > 0;
}
}
