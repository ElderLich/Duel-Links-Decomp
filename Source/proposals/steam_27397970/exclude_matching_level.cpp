#include "steam_callbacks.hpp"

namespace steam_callbacks
{
extern "C" int excludeMatchingLevel(int player, int zone, int index, int,
                                    const SelectionCard*, const int* excludedLevel) noexcept
{
    const int level = cardLevel(player, zone, index);
    return level != *excludedLevel;
}
}
