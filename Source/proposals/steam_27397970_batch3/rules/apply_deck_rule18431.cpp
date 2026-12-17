#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyDeckRule18431(const SelectionRow* row, int player, int) noexcept
{
    if (!effectState->activeEffect)
        return;
    scanDeck(player, row->cardID, row->variant, filterDeckRule18431,
             nullptr, row->mask, 0x80);
}
}
