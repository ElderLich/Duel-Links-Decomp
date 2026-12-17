#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyHandRule22072(const SelectionRow* row, unsigned player, int slot) noexcept
{
    int parameter = static_cast<int>(1u - player);
    return checkHandSlot(player, row->cardID, slot, row->variant, filterHandRule22072,
                         &parameter, row->mask, 0);
}
}
