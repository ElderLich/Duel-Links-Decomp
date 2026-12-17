#include "priority.hpp"

namespace steam_priority
{
extern "C" int matchesFirstFieldRow(const Effect* effect, int player, int position) noexcept
{
    const FieldRule* rule = findFieldRule(effect->cardID, 0);
    if (!rule)
        return 0;
    return checkFieldMasks(effect, player, position, rule->additionalMask,
                           rule->primaryMask, rule->parameter, rule->flags);
}
}
