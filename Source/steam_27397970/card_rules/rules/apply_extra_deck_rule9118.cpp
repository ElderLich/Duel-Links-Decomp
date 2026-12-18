#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyExtraDeckRule9118(const SelectionRow* row, int player, int parameter) noexcept
{
    const unsigned mask = row->mask | 0x800u;
    return scanExtraDeck(player, row->cardID, row->variant, filterExtraDeckRule9118,
                         &parameter, mask, 0x100);
}
}
