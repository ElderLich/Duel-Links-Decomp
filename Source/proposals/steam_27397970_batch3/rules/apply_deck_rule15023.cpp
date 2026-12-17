#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyDeckRule15023(const SelectionRow* row, int player, unsigned char value) noexcept
{
    int parameter = value;
    return scanDeck(player, row->cardID, row->variant, filterDeckRule15023,
                    &parameter, row->mask, 0);
}
}
