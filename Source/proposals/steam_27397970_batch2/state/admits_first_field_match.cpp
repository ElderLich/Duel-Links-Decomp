#include "state.hpp"

namespace steam_state
{
extern "C" int admitsFirstFieldMatch(Effect* effect, EffectInput*) noexcept
{
    if (hasAdmissionException(effect))
        return 1;
    return scanField(effect, matchesFirstFieldRow, 0, searchMode(*effect), 0) != 0;
}
}
