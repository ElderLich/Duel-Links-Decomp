#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyExtraDeckRule15286(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanExtraDeck(player, row->cardID, row->variant, filterExtraDeckRule15286,
                         &parameter, row->mask, 0);
}
}
