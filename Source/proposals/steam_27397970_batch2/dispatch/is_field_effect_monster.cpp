#include "dispatch.hpp"

namespace steam_dispatch
{
extern "C" int isFieldEffectMonster(unsigned player, int position) noexcept
{
    // The classification can be negative, so a nonzero test is insufficient.
    return classifyFieldMonster(player, position, 0) > 0;
}
}
