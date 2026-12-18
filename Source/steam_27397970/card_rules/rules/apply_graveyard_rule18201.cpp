#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyGraveyardRule18201(const SelectionRow* row, int player, int) noexcept
{
    int parameter = row->parameter;
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRule18201,
                         &parameter, row->mask, 1);
}
}
