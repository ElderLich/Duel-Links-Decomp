#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyExtraDeckRule12939(const SelectionRow* row, int player, int) noexcept
{
    int parameter = 0x78;
    return scanExtraDeck(player, row->cardID, row->variant, filterExtraDeckRule12939,
                         &parameter, row->mask, 0x1002);
}
}
