#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyExtraDeckRule14124(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameters[] = {value, 0};
    return scanExtraDeck(player, row->cardID, row->variant, filterExtraDeckRule14124,
                         parameters, row->mask, 0x100);
}
}
