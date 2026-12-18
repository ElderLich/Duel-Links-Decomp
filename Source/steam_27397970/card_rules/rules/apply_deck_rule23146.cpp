#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyDeckRule23146(const SelectionRow* row, int player, int) noexcept
{
    if (!effectState->activeEffect)
        return;
    scanDeck(player, row->cardID, row->variant, filterDeckRule23146,
             nullptr, row->mask, 0);
}
}
