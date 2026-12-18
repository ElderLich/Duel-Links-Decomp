#include "state.hpp"

namespace steam_state
{
extern "C" int candidateHasMarker(int, int, int, int marker, const SelectionCard* card, const int*) noexcept
{
    const int flags = card->flags;
    const int instance = (flags >> 8) * 2 + (flags & 1);
    return instanceHasMarker(instance, marker);
}
}
