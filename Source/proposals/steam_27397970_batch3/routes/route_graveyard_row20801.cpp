#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeGraveyardRow20801(const SelectionRow* row, int player, int) noexcept
{
    int parameter = player;
    const int graveyardCardID = row->cardID;
    const int graveyardVariant = row->variant;
    const unsigned graveyardMask = row->mask;
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  filterRouteRow20801, &parameter, graveyardMask, 0);
    return scanGraveyard(player, graveyardCardID, graveyardVariant,
                         filterRouteRow20801, &parameter, graveyardMask, 1);
}
}
