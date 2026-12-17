#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyDeckRule11549(const SelectionRow* row, int player, int) noexcept
{
    int parameter = row->parameter;
    return scanDeck(player, row->cardID, row->variant, filterDeckRule11549,
                    &parameter, row->mask, 0);
}
}
