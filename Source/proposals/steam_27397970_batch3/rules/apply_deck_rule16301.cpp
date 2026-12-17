#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyDeckRule16301(const SelectionRow* row, int player, unsigned char value) noexcept
{
    int parameter = value;
    return scanDeck(player, row->cardID, row->variant, filterDeckRule16301,
                    &parameter, row->mask, 0x100);
}
}
