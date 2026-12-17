#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyHandRule17621(const SelectionRow* row, unsigned player, int slot) noexcept
{
    if (!effectState->activeEffect)
        return;
    checkHandSlot(player, row->cardID, slot, row->variant, filterHandRule16477,
                  nullptr, row->mask, 0);
}
}
