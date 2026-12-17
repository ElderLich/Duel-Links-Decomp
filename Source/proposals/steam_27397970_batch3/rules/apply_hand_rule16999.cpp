#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyHandRule16999(const SelectionRow* row, unsigned player, int slot) noexcept
{
    if (!effectState->activeEffect)
        return;
    checkHandSlot(player, row->cardID, slot, row->variant, filterHandRule16999,
                  nullptr, row->mask, 1);
}
}
