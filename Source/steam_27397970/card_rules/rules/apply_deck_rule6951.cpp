#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyDeckRule6951(const SelectionRow* row, int player, unsigned value) noexcept
{
    value >>= 1;
    unsigned limit = value;
    if (limit > 12)
        limit = 12;
    else if (!limit)
        return;
    const unsigned mask = row->mask | ((limit | 0x20u) << 17);
    scanDeck(player, row->cardID, row->variant, nullptr,
             nullptr, mask, 4);
}
}
