#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyExtraDeckRule6901(const SelectionRow* row, int player, int parameter) noexcept
{
    const unsigned mask = row->mask | 0x700u;
    return scanExtraDeck(player, row->cardID, row->variant, filterExtraDeckRule6901,
                         &parameter, mask, 0x100);
}
}
