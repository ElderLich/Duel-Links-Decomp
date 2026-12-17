#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyDeckRule7282(const SelectionRow* row, int player, int parameter) noexcept
{
    const int mode = row->cardID == 13491 ? 0x200 : 0;
    return scanDeck(player, row->cardID, row->variant, filterDeckRule7282,
                    &parameter, row->mask, mode);
}
}
