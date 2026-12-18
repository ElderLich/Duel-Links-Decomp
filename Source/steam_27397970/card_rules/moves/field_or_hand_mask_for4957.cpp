#include "moves.hpp"

namespace steam_moves
{
extern "C" int fieldOrHandMaskFor4957(int, int position) noexcept
{
    if (position <= 6)
        return 16;
    if (position != 13)
        return 0;
    return queryFieldCard(-1, 4957, 0, 18, -1, 0, 0, 0) ? 80 : 16;
}
}
