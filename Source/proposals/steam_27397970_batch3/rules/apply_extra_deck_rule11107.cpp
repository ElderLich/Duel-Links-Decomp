#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyExtraDeckRule11107(const SelectionRow* row, int player, unsigned short packed) noexcept
{
    const int mode = packed >> 8 ? 2 : 0x102;
    int parameter = packed & 0xff;
    return scanExtraDeck(player, row->cardID, row->variant, filterExtraDeckRule11107,
                         &parameter, row->mask, mode);
}
}
