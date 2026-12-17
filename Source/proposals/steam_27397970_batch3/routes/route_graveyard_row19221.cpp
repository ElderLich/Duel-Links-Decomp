#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeGraveyardRow19221(const SelectionRow* row, int player, int value) noexcept
{
    int parameter = value;
    const int graveyardCardID = row->cardID;
    const int graveyardVariant = row->variant;
    const unsigned graveyardMask = row->mask;
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  filterRouteRow19221, &parameter, graveyardMask, 0xc);
    return scanGraveyard(player, graveyardCardID, graveyardVariant,
                         filterRouteRow19221, &parameter, graveyardMask, 0xd);
}
}
