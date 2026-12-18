#include "fields.hpp"

namespace steam_fields
{
extern "C" int requestMode342(Effect* effect, EffectInput* input) noexcept
{
    return chooseMode(effect, input, 342);
}
}
