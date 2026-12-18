#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeGraveyardRow17187(const SelectionRow* row, int player, int) noexcept
{
    int parameter = player;
    const int graveyardCardID = row->cardID;
    const int graveyardVariant = row->variant;
    const unsigned graveyardMask = row->mask;
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  filterRouteRow17187, &parameter, graveyardMask, 0x1001);
    return scanGraveyard(player, graveyardCardID, graveyardVariant,
                         filterRouteRow17187, &parameter, graveyardMask, 0x1000);
}
}
