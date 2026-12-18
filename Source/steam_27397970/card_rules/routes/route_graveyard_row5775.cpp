#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeGraveyardRow5775(const SelectionRow* row, int player, int) noexcept
{
    int parameter = player;
    const int graveyardCardID = row->cardID;
    const int graveyardVariant = row->variant;
    const unsigned graveyardMask = row->mask;
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  filterRouteRow5775, &parameter, graveyardMask, 8);
    return scanGraveyard(player, graveyardCardID, graveyardVariant,
                         filterRouteRow5775, &parameter, graveyardMask, 9);
}
}
