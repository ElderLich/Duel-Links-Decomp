#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyExtraDeckRule11549(const SelectionRow* row, int player, int) noexcept
{
    int parameter = row->parameter;
    return scanExtraDeck(player, row->cardID, row->variant, filterExtraDeckRule11549,
                         &parameter, row->mask, 0);
}
}
