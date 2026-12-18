#include "gates.hpp"

namespace steam_gates
{
extern "C" int mainPhaseSkill677And678(int slot) noexcept
{
    const auto phase = gateDuel->phase;
    return (phase == 2 || phase == 4) && checkSkill677And678(slot) > 0;
}
}
