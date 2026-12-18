#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyExtraDeckRule10292(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanExtraDeck(player, row->cardID, row->variant, filterExtraDeckRule10292,
                         &parameter, row->mask, 0);
}
}
