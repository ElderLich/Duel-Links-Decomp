#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyDeckRule15473(const SelectionRow* row, int player, int) noexcept
{
    int parameter = row->parameter;
    return scanDeck(player, row->cardID, row->variant, filterGraveyardRule11915,
                    &parameter, row->mask, 0x200);
}
}
