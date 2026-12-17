#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeGraveyardRow19914(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = value;
    const int graveyardCardID = row->cardID;
    const int graveyardVariant = row->variant;
    const unsigned graveyardMask = row->mask;
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  filterRouteRow19914, &parameter, graveyardMask, 0);
    return scanGraveyard(player, graveyardCardID, graveyardVariant,
                         filterRouteRow19914, &parameter, graveyardMask, 1);
}
}
