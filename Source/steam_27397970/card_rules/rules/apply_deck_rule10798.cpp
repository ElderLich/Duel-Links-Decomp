#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyDeckRule10798(const SelectionRow* row, int player, int parameter) noexcept
{
    if (!parameter)
        return;
    scanDeck(player, row->cardID, row->variant, filterDeckRule10798,
             &parameter, row->mask, 0);
}
}
