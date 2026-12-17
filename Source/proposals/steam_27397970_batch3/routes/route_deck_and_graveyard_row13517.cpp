#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeDeckAndGraveyardRow13517(const SelectionRow* row, int player, int value) noexcept
{
    int parameter = value;
    scanDeck(player, row->cardID, row->variant,
             filterRouteRow13517, &parameter, row->mask, 4);
    return scanGraveyard(player, row->cardID, row->variant,
                         filterRouteRow13517, &parameter, row->mask, 0xc);
}
}
