#include "steam_callbacks.hpp"

namespace steam_callbacks
{
// The caller interprets this code. Neither pointer is read by this entry.
extern "C" unsigned admissionCode(const Effect*, const EffectInput*) noexcept
{
    return 2u;
}
}
