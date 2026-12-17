#include "gates.hpp"

namespace steam_gates
{
extern "C" int offerWithFlag14Clear(Effect* effect, EffectInput*) noexcept
{
    return hasAdmissionException(effect) || (sourcePlayer(*effect).flags & 0x4000) == 0;
}
}
