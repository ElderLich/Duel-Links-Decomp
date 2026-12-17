#include "moves.hpp"

namespace steam_moves
{
extern "C" int countBothSidesByRule(int cardID, int rule, int parameter) noexcept
{
    return queryFieldCard(-1, cardID, 0, 18, -1, rule, parameter, 0);
}
}
