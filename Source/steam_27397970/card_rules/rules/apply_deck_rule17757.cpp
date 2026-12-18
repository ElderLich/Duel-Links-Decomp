#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyDeckRule17757(const SelectionRow* row, int player, int parameter) noexcept
{
    if (!effectState->activeEffect)
        return;
    scanDeck(player, row->cardID, row->variant, filterDeckRule17757,
             &parameter, row->mask, 0);
}
}
