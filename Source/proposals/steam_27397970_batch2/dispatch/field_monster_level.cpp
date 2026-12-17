#include "dispatch.hpp"

namespace steam_dispatch
{
extern "C" int fieldMonsterLevel(unsigned player, int position) noexcept
{
    return resolveMonsterLevel(nullptr, player, position, 0);
}
}
