#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyGraveyardRule17134(const SelectionRow* row, int player, int) noexcept
{
    int parameter = 5;
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRule15612,
                         &parameter, row->mask, 8);
}
}
