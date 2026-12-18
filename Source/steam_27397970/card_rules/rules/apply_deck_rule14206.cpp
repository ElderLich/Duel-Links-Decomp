#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyDeckRule14206(const SelectionRow* row, int player, int parameter) noexcept
{
    const int mode = (parameter & 1) << 9;
    return scanDeck(player, row->cardID, row->variant, filterDeckRule14206,
                    &parameter, row->mask, mode);
}
}
