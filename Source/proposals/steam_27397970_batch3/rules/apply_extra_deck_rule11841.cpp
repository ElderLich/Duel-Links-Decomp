#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyExtraDeckRule11841(const SelectionRow* row, int player, int parameter) noexcept
{
    const unsigned mask = row->mask | 0x900u;
    return scanExtraDeck(player, row->cardID, row->variant, filterExtraDeckRule11841,
                         &parameter, mask, 0x2100);
}
}
