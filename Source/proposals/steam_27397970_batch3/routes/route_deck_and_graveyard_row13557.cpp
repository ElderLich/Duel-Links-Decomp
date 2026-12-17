#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeDeckAndGraveyardRow13557(const SelectionRow* row, int player, int value) noexcept
{
    int parameter = value;
    scanDeck(player, row->cardID, row->variant,
             filterRouteRow13557, &parameter, row->mask, 4);
    return scanGraveyard(player, row->cardID, row->variant,
                         filterRouteRow13557, &parameter, row->mask, 0xc);
}
}
