#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyExtraDeckRule13851(const SelectionRow* row, int player, int) noexcept
{
    int parameter = row->parameter;
    return scanExtraDeck(player, row->cardID, row->variant, filterExtraDeckRule13851,
                         &parameter, row->mask, 2);
}
}
