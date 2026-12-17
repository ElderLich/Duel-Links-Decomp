#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeGraveyardRow12360(const SelectionRow* row, int player, int) noexcept
{
    int parameter = row->parameter;
    const int graveyardCardID = row->cardID;
    const int graveyardVariant = row->variant;
    const unsigned graveyardMask = row->mask;
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  filterRouteRow12360, &parameter, graveyardMask, 8);
    return scanGraveyard(player, graveyardCardID, graveyardVariant,
                         filterRouteRow12360, &parameter, graveyardMask, 9);
}
}
