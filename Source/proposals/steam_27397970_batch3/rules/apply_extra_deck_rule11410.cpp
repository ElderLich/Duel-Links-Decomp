#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyExtraDeckRule11410(const SelectionRow* row, int player, int parameter) noexcept
{
    const unsigned mask = row->mask | 0x700u;
    return scanExtraDeck(player, row->cardID, row->variant, filterExtraDeckRule11410,
                         &parameter, mask, 0);
}
}
