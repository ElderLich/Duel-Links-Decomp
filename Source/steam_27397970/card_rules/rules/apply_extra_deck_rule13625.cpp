#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyExtraDeckRule13625(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanExtraDeck(player, row->cardID, row->variant, filterExtraDeckRule13625,
                         &parameter, row->mask, 0x100);
}
}
