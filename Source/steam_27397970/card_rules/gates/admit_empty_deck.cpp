#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitEmptyDeck(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
        return sourcePlayer(*effect).deckCount == 0;
    return 1;
}
}
