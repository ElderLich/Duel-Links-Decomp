#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyExtraDeckRule16237(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = value;
    return scanExtraDeck(player, row->cardID, row->variant, filterExtraDeckRule16237,
                         &parameter, row->mask, 0x80);
}
}
