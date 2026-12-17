#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyExtraDeckRule10405(const SelectionRow* row, int player, int parameter) noexcept
{
    const unsigned mask = row->mask | 0x900u;
    return scanExtraDeck(player, row->cardID, row->variant, filterExtraDeckRule10405,
                         &parameter, mask, 0x2100);
}
}
