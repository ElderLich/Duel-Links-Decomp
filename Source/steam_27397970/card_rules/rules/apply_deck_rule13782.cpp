#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyDeckRule13782(const SelectionRow* row, int player, int) noexcept
{
    if (!effectState->activeEffect)
        return;
    scanDeck(player, row->cardID, row->variant, filterDeckRule13782,
             nullptr, row->mask, 0);
}
}
