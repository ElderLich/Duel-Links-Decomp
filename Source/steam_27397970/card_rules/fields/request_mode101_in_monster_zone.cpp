#include "fields.hpp"

namespace steam_fields
{
extern "C" int requestMode101InMonsterZone(Effect* effect, EffectInput* input) noexcept
{
    if (effect->position <= 6)
        return chooseMode(effect, input, 101);
    return 1;
}
}
