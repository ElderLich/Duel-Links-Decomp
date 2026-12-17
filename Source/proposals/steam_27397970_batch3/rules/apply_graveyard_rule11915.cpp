#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyGraveyardRule11915(const SelectionRow* row, int player, int) noexcept
{
    int parameter = row->parameter;
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRule11915,
                         &parameter, row->mask, 0x60);
}
}
