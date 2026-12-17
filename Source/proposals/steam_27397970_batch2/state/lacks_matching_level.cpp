#include "state.hpp"

namespace steam_state
{
extern "C" int lacksMatchingLevel(int player, int zone, int index, int, const SelectionCard*, const int*) noexcept
{
    const int level = cardLevel(player, zone, index);
    return countFieldLevel(player, level) == 0;
}
}
