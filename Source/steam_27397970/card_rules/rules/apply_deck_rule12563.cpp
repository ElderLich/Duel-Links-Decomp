#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyDeckRule12563(const SelectionRow* row, int player, int) noexcept
{
    int parameter = row->parameter;
    return scanDeck(player, row->cardID, row->variant, filterDeckRule12563,
                    &parameter, row->mask, 0x204);
}
}
