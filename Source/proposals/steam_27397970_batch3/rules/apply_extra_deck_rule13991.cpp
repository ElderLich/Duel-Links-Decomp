#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyExtraDeckRule13991(const SelectionRow* row, int player, int parameter) noexcept
{
    const unsigned mask = row->mask | 0x700u;
    return scanExtraDeck(player, row->cardID, row->variant, filterExtraDeckRule13991,
                         &parameter, mask, 0x100);
}
}
