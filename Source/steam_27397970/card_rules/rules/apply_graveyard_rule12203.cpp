#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyGraveyardRule12203(const SelectionRow* row, int player, int) noexcept
{
    const unsigned mask = row->mask | 0x220000u;
    int parameter = row->variant;
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRule10455,
                         &parameter, mask, 8);
}
}
