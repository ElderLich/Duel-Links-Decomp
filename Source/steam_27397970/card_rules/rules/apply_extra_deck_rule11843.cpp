#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyExtraDeckRule11843(const SelectionRow* row, int player, int) noexcept
{
    const unsigned mask = row->mask | 0x700u;
    int parameter = row->parameter;
    return scanExtraDeck(player, row->cardID, row->variant, filterExtraDeckRule11843,
                         &parameter, mask, 0x100);
}
}
