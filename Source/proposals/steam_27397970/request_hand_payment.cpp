#include "steam_callbacks.hpp"

namespace steam_callbacks
{
extern "C" int requestHandPayment(const Effect* effect, const EffectInput*) noexcept
{
    if (!bypassPayment(effect))
    {
        const int count = discardCount(effect);
        if (count > 0)
            requestDiscard(effect->player, count, 0);
    }
    // Completion of this callback does not require a discard request.
    return 1;
}
}
