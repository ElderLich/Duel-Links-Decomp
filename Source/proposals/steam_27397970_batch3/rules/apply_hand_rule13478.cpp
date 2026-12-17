#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyHandRule13478(const SelectionRow* row, unsigned player, int slot) noexcept
{
    int parameter = row->variant;
    return checkHandSlot(player, row->cardID, slot, row->variant, filterHandRule13478,
                         &parameter, row->mask, 1);
}
}
