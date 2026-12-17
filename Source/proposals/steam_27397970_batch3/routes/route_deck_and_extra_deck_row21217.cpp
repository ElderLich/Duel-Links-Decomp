#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeDeckAndExtraDeckRow21217(const SelectionRow* row, int player, int value) noexcept
{
    int parameter = value;
    scanDeck(player, row->cardID, row->variant,
             filterRouteRow21217, &parameter, row->mask, 0);
    return scanExtraDeck(player, row->cardID, row->variant,
                         filterRouteRow21217, &parameter, row->mask, 0);
}
}
