#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyGraveyardRule7649(const SelectionRow* row, int player, int) noexcept
{
    const int mode = row->cardID == 16512 ? 16 : 8;
    int parameter = player;
    return scanGraveyard(player, row->cardID, row->variant, filterRouteRow10568,
                         &parameter, row->mask, mode);
}
}
