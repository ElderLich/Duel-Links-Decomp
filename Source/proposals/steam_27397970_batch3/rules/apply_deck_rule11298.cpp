#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyDeckRule11298(const SelectionRow* row, int player, int) noexcept
{
    int parameter = 0;
    return scanDeck(player, row->cardID, row->variant, filterDeckRow10953,
                    &parameter, row->mask, 4);
}
}
