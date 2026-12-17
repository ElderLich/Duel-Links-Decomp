#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyHandRule15973(const SelectionRow* row, unsigned player, int slot) noexcept
{
    int parameter = row->variant;
    return checkHandSlot(player, row->cardID, slot, row->variant, filterHandRule15973,
                         &parameter, row->mask, 1);
}
}
