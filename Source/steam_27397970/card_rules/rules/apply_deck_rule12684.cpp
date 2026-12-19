#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyDeckRule12684(const SelectionRow* row, int player, unsigned value) noexcept
{
    const unsigned limit = value < 12 ? value : 12;
    if (!limit)
        return;
    const unsigned mask = row->mask | ((limit | 0x20u) << 17);
    scanDeck(player, row->cardID, row->variant, nullptr,
             nullptr, mask, 0x110);
}
}
