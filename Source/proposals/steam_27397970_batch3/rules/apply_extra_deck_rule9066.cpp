#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyExtraDeckRule9066(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanExtraDeck(player, row->cardID, row->variant, filterExtraDeckRule9066,
                         &parameter, row->mask, 0);
}
}
