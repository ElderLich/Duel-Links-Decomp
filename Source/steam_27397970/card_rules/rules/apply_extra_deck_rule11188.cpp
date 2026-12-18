#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyExtraDeckRule11188(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanExtraDeck(player, row->cardID, row->variant, filterExtraDeckRule11188,
                         &parameter, row->mask, 0);
}
}
