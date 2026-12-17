#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyExtraDeckRule22929(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanExtraDeck(player, row->cardID, row->variant, filterExtraDeckRule22929,
                         &parameter, row->mask, 0);
}
}
