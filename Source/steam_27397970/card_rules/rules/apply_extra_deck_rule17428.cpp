#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyExtraDeckRule17428(const SelectionRow* row, int player, unsigned value) noexcept
{
    const unsigned mask = row->mask | 0x900u;
    int parameter = static_cast<int>(value & ~0x20000000u);
    return scanExtraDeck(player, row->cardID, row->variant, filterExtraDeckRule17428,
                         &parameter, mask, 0x2100);
}
}
