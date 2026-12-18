#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyHandRule3731(const SelectionRow* row, unsigned player, int slot) noexcept
{
    int parameter = row->parameter;
    return checkHandSlot(player, row->cardID, slot, row->variant, filterGraveyardRow11287,
                         &parameter, row->mask, 1);
}
}
