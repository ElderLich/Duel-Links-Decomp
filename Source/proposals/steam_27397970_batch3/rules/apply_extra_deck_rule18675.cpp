#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyExtraDeckRule18675(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = value;
    return scanExtraDeck(player, row->cardID, row->variant, filterExtraDeckRule18675,
                         &parameter, row->mask, 0x1002);
}
}
