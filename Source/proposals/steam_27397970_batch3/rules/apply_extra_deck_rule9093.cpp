#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyExtraDeckRule9093(const SelectionRow* row, int player, unsigned short fallback) noexcept
{
    int parameter = row->parameter == -1 ? fallback : row->parameter;
    return scanExtraDeck(player, row->cardID, row->variant, row->predicate,
                         &parameter, row->mask, 0);
}
}
