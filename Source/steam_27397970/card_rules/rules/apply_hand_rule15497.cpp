#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyHandRule15497(const SelectionRow* row, unsigned player, int slot) noexcept
{
    int parameter = row->variant;
    return checkHandSlot(player, row->cardID, slot, row->variant, filterHandRule15497,
                         &parameter, row->mask, 0);
}
}
