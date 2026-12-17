#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyDeckRule6951(const SelectionRow* row, int player, unsigned value) noexcept
{
    value >>= 1;
    if (!value)
        return;
    const unsigned limit = value < 12 ? value : 12;
    const unsigned mask = row->mask | ((limit | 0x20u) << 17);
    scanDeck(player, row->cardID, row->variant, nullptr,
             nullptr, mask, 4);
}
}
