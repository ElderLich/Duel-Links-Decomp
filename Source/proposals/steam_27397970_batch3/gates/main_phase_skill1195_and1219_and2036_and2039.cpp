#include "gates.hpp"

namespace steam_gates
{
extern "C" int mainPhaseSkill1195And1219And2036And2039(int slot) noexcept
{
    const auto phase = gateDuel->phase;
    return (phase == 2 || phase == 4) && checkSkill1195And1219And2036And2039(slot) > 0;
}
}
