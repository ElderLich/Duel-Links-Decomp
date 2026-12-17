#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyHandRule14678(const SelectionRow* row, unsigned player, int slot) noexcept
{
    int parameter = row->variant;
    return checkHandSlot(player, row->cardID, slot, row->variant, filterHandRule14678,
                         &parameter, row->mask, 2);
}
}
