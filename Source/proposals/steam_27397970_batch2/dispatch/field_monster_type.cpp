#include "dispatch.hpp"

namespace steam_dispatch
{
extern "C" int fieldMonsterType(unsigned player, int position) noexcept
{
    return resolveMonsterType(nullptr, player, position, -1);
}
}
