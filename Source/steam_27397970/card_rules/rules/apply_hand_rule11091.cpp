#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyHandRule11091(const SelectionRow* row, unsigned player, int slot) noexcept
{
    int parameter = row->parameter;
    return checkHandSlot(player, row->cardID, slot, row->variant, filterHandRule11091,
                         &parameter, row->mask, 0);
}
}
