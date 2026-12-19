#include "steam_callbacks.hpp"

namespace steam_callbacks
{
extern "C" int excludeSourceInstance(int, int, int, int,
                                     const SelectionCard* card, const int*) noexcept
{
    const Effect* source = effectState->activeEffect;
    if (source)
    {
        const int flags = card->flags;
        const int candidate = (flags >> 8) * 2 + (flags & 1);
        if (candidate != instance(*source))
            return 1;
    }
    else
        return 1;
    return 0;
}
}
