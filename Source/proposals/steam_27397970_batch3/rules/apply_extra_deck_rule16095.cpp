#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyExtraDeckRule16095(const SelectionRow* row, int player, int) noexcept
{
    int parameter = row->parameter;
    return scanExtraDeck(player, row->cardID, row->variant, filterExtraDeckRule16095,
                         &parameter, row->mask, 0x42);
}
}
