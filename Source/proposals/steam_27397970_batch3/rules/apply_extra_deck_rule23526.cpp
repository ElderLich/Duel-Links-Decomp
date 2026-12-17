#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyExtraDeckRule23526(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanExtraDeck(player, row->cardID, row->variant, filterExtraDeckRule23526,
                         &parameter, row->mask, 8);
}
}
