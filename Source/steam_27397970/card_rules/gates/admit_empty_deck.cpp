#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitEmptyDeck(Effect* effect, EffectInput*) noexcept
{
    return hasAdmissionException(effect) || sourcePlayer(*effect).deckCount == 0;
}
}
