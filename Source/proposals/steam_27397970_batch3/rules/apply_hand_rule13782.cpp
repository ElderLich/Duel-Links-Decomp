#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyHandRule13782(const SelectionRow* row, unsigned player, int slot) noexcept
{
    if (!effectState->activeEffect)
        return;
    checkHandSlot(player, row->cardID, slot, row->variant, filterHandRule13782,
                  nullptr, row->mask, 0x40);
}
}
