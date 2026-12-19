#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyHandRule19192(const SelectionRow* row, unsigned player, int slot) noexcept
{
    const auto* effect = effectState->activeEffect;
    const bool skip = effect && effect->extra[0];
    const auto predicate = skip ? nullptr : filterHandRule19192;
    return checkHandSlot(player, row->cardID, slot, row->variant, predicate,
                         nullptr, row->mask, 0);
}
}
