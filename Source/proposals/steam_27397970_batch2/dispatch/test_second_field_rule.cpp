#include "dispatch.hpp"

namespace steam_dispatch
{
extern "C" int testSecondFieldRule(const Effect* effect, int player, int position) noexcept
{
    const FieldRule* rule = findFieldRule(effect->cardID, 1);
    return evaluateFieldRule(effect, player, position, rule);
}
}
