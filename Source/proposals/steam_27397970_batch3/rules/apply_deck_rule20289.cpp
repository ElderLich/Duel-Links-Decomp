#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyDeckRule20289(const SelectionRow* row, int player, int) noexcept
{
    if (!effectState->activeEffect)
        return;
    scanDeck(player, row->cardID, row->variant, filterDeckRule20289,
             nullptr, row->mask, 0);
}
}
