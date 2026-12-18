#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeGraveyardRow7254(const SelectionRow* row, int player, int) noexcept
{
    int parameter = row->parameter;
    const int graveyardCardID = row->cardID;
    const int graveyardVariant = row->variant;
    const unsigned graveyardMask = row->mask;
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  filterRouteRow7254, &parameter, graveyardMask, 0xc);
    return scanGraveyard(player, graveyardCardID, graveyardVariant,
                         filterRouteRow7254, &parameter, graveyardMask, 0xd);
}
}
