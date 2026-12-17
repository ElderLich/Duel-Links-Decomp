#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyHandRule15853(const SelectionRow* row, unsigned player, int slot) noexcept
{
    int parameter = row->parameter;
    return checkHandSlot(player, row->cardID, slot, row->variant, filterHandRule15853,
                         &parameter, row->mask, 0x20);
}
}
