#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyDeckRule18734(const SelectionRow* row, int player, unsigned packed) noexcept
{
    const unsigned limit = (packed >> 16) & 0xff;
    if (!limit || limit > 7)
        return;
    const unsigned mask = row->mask | (limit << 23);
    int parameter = packed & 0xffff;
    scanDeck(player, row->cardID, row->variant, filterDeckRow7618,
             &parameter, mask, 4);
}
}
