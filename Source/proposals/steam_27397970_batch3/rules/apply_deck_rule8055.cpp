#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyDeckRule8055(const SelectionRow* row, int player, unsigned short value) noexcept
{
    if (!value)
        return;
    int parameter = value;
    scanDeck(player, row->cardID, row->variant, matchesLevelMask,
             &parameter, row->mask, 0);
}
}
