#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyGraveyardRule9448(const SelectionRow* row, int player, int) noexcept
{
    int parameter = row->parameter > 0 ? row->parameter : row->cardID;
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRule9448,
                         &parameter, row->mask, 8);
}
}
