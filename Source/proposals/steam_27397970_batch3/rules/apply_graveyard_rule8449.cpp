#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyGraveyardRule8449(const SelectionRow* row, int player, int) noexcept
{
    int parameter = 0xffff;
    return scanGraveyard(player, row->cardID, row->variant, filterDeckRule12563,
                         &parameter, row->mask, 0x1000);
}
}
