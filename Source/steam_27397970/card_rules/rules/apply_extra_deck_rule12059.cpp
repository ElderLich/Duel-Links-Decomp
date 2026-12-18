#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyExtraDeckRule12059(const SelectionRow* row, int player, int parameter) noexcept
{
    const int mode = (parameter & 0xf0000000u) == 0x30000000u ? 4 : 0x1002;
    return scanExtraDeck(player, row->cardID, row->variant, matchesLevelMask,
                         &parameter, row->mask, mode);
}
}
