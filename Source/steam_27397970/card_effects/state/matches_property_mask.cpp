#include "state.hpp"

namespace steam_state
{
extern "C" int matchesPropertyMask(int player, int zone, int index, int, const SelectionCard*, const int* mask) noexcept
{
    const unsigned properties = candidatePropertyMask(player, zone, index);
    return (properties & static_cast<unsigned>(*mask)) != 0;
}
}
