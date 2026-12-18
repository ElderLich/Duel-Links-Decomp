#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyExtraDeckRule12088(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanExtraDeck(player, row->cardID, row->variant, filterExtraDeckRule12088,
                         &parameter, row->mask, 2);
}
}
