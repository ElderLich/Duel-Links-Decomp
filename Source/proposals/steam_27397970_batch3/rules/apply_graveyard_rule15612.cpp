#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyGraveyardRule15612(const SelectionRow* row, int player, int) noexcept
{
    int parameter = 4;
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRule15612,
                         &parameter, row->mask, 0x8000);
}
}
