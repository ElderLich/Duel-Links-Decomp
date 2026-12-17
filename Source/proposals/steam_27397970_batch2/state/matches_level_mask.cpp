#include "state.hpp"

namespace steam_state
{
extern "C" int matchesLevelMask(int player, int zone, int index, int, const SelectionCard*, const int* mask) noexcept
{
    // Capture the mask before the level lookup. The shift uses five count bits.
    const unsigned levels = static_cast<unsigned>(*mask);
    const int level = cardLevel(player, zone, index);
    if (!level)
        return 0;
    return (levels >> (static_cast<unsigned>(level) & 31u)) & 1u;
}
}
