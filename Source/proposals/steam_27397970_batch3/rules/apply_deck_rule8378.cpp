#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyDeckRule8378(const SelectionRow* row, int player, unsigned short limit) noexcept
{
    if (!limit || limit > 12)
        return;
    const unsigned mask = row->mask | (static_cast<unsigned>(limit) << 17);
    scanDeck(player, row->cardID, row->variant, nullptr,
             nullptr, mask, 4);
}
}
