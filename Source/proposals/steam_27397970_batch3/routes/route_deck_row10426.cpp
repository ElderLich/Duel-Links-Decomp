#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeDeckRow10426(const SelectionRow* row, int player, int value) noexcept
{
    int parameter = value;
    scanDeck(player, row->cardID, row->variant,
             filterRouteRow10426, &parameter, row->mask, 0);
    return scanDeck(player, row->cardID, row->variant,
                    filterRouteRow10426, &parameter, row->mask, 1);
}
}
