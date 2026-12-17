#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeGraveyardRow10820(const SelectionRow* row, int player, int value) noexcept
{
    int parameter = value;
    const int graveyardCardID = row->cardID;
    const int graveyardVariant = row->variant;
    const unsigned graveyardMask = row->mask;
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  filterRouteRow10820, &parameter, graveyardMask, 0x44);
    return scanGraveyard(player, graveyardCardID, graveyardVariant,
                         filterRouteRow10820, &parameter, graveyardMask, 0x45);
}
}
