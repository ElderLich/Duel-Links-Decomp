#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyDeckRule5131(const SelectionRow* row, int player, unsigned value) noexcept
{
    const unsigned limit = value + 1;
    if (limit > 12)
        return;
    const unsigned mask = row->mask | (static_cast<unsigned>(limit) << 17);
    scanDeck(player, row->cardID, row->variant, nullptr,
             nullptr, mask, 4);
}
}
