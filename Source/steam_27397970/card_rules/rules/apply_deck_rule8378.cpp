#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyDeckRule8378(const SelectionRow* row, int player, unsigned short limit) noexcept
{
    const unsigned count = limit;
    if (!count)
        return;
    if (static_cast<int>(count) > 12)
        return;
    const unsigned mask = row->mask | (count << 17);
    scanDeck(player, row->cardID, row->variant, nullptr,
             nullptr, mask, 4);
}
}
