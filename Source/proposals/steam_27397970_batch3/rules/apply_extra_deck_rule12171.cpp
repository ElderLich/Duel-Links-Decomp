#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyExtraDeckRule12171(const SelectionRow* row, int player, unsigned char value) noexcept
{
    int parameter = (value << 8) | (player & 0xff);
    return scanExtraDeck(player, row->cardID, row->variant, filterRouteRow7449,
                         &parameter, row->mask, 0x80);
}
}
