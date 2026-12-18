#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyExtraDeckRule10326(const SelectionRow* row, int player, unsigned short value) noexcept
{
    const unsigned mask = row->mask | 0x700u;
    int parameter = value;
    return scanExtraDeck(player, row->cardID, row->variant, filterExtraDeckRule13851,
                         &parameter, mask, 0x100);
}
}
