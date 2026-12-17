#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeGraveyardRow11188(const SelectionRow* row, int player, int value) noexcept
{
    int parameter = value;
    const int graveyardCardID = row->cardID;
    const int graveyardVariant = row->variant;
    const unsigned graveyardMask = row->mask;
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  filterRouteRow11188, &parameter, graveyardMask, 0);
    return scanGraveyard(player, graveyardCardID, graveyardVariant,
                         filterRouteRow11188, &parameter, graveyardMask, 1);
}
}
