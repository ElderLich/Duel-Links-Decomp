#include "dispatch.hpp"

namespace steam_dispatch
{
extern "C" int fieldCardID(unsigned player, int position) noexcept
{
    return resolveFieldCardID(player, position, 0);
}
}
