#include "dispatch.hpp"

namespace steam_dispatch
{
extern "C" void readFieldStats(unsigned player, int position, FieldStats* output) noexcept
{
    computeFieldStats(player, position, output, 0, 0);
}
}
