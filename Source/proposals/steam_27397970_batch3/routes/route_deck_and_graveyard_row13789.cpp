#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeDeckAndGraveyardRow13789(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = value;
    scanDeck(player, row->cardID, row->variant,
             filterRouteRow13789, &parameter, row->mask, 4);
    return scanGraveyard(player, row->cardID, row->variant,
                         filterRouteRow13789, &parameter, row->mask, 0xc);
}
}
