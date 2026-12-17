#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyGraveyardRule14992(const SelectionRow* row, int player, int) noexcept
{
    int parameter = row->variant;
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRule14992,
                         &parameter, row->mask, 0x1000);
}
}
