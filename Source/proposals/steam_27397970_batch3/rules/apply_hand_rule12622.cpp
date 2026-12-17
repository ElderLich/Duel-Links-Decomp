#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyHandRule12622(const SelectionRow* row, unsigned player, int slot) noexcept
{
    const unsigned mask = row->mask | 0x220000u;
    int parameter = static_cast<int>(row->mask);
    return checkHandSlot(player, row->cardID, slot, row->variant, filterHandRule12622,
                         &parameter, mask, 0);
}
}
