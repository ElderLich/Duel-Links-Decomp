#include "gates.hpp"

namespace steam_gates
{
extern "C" int offerWithoutLink20334(Effect* effect, EffectInput*) noexcept
{
    return hasAdmissionException(effect) || !findPlayerLink(sourcePlayer(*effect), 20334);
}
}
