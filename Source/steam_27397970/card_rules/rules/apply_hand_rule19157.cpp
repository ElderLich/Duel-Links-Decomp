#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyHandRule19157(const SelectionRow* row, unsigned player, int slot) noexcept
{
    if (!effectState->activeEffect)
        return;
    checkHandSlot(player, row->cardID, slot, row->variant, filterHandRule19157,
                  nullptr, row->mask, 0x400);
}
}
