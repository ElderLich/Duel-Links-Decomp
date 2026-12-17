#include "queries.hpp"

namespace steam_queries
{
extern "C" int chooseWithMode357(Effect* effect, EffectInput* input) noexcept
{
    return chooseMode(effect, input, 357);
}
}
