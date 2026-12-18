#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeDeckAndGraveyardRow21472(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = value;
    scanDeck(player, row->cardID, row->variant,
             filterRouteRow21472, &parameter, row->mask, 2);
    return scanGraveyard(player, row->cardID, row->variant,
                         filterRouteRow21472, &parameter, row->mask, 4);
}
}
