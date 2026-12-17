#include "steam_callbacks.hpp"

namespace steam_callbacks
{
extern "C" int excludeSourceInstance(int, int, int, int,
                                     const SelectionCard* card, const int*) noexcept
{
    const Effect* source = effectState->activeEffect;
    if (!source)
        return 1;

    // Bits one through seven carry flags unrelated to the instance.
    const int flags = card->flags;
    const int candidate = (flags >> 8) * 2 + (flags & 1);
    return candidate != instance(*source);
}
}
