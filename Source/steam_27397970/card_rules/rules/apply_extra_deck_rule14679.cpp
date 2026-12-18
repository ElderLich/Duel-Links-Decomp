#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyExtraDeckRule14679(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanExtraDeck(player, row->cardID, row->variant, filterExtraDeckRule14679,
                         &parameter, row->mask, 0x100);
}
}
