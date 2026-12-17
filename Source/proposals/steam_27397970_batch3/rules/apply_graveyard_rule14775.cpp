#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyGraveyardRule14775(const SelectionRow* row, int player, int value) noexcept
{
    int parameters[] = {value, 0};
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRule14775,
                         parameters, row->mask, 8);
}
}
