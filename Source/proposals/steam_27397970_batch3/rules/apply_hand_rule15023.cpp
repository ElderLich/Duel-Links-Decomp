#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyHandRule15023(const SelectionRow* row, unsigned player, int slot) noexcept
{
    const auto* effect = effectState->activeEffect;
    const auto predicate = effect && effect->extra[0] ? nullptr : filterHandRule15023;
    return checkHandSlot(player, row->cardID, slot, row->variant, predicate,
                         nullptr, row->mask, 0);
}
}
