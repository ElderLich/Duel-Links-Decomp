#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyExtraDeckRule12715(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanExtraDeck(player, row->cardID, row->variant, filterExtraDeckRule12715,
                         &parameter, row->mask, 0x80);
}
}
