#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeGraveyardRow15586(const SelectionRow* row, int player, int) noexcept
{
    int parameter = player;
    const int graveyardCardID = row->cardID;
    const int graveyardVariant = row->variant;
    const unsigned graveyardMask = row->mask;
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  filterRouteRow15586, &parameter, graveyardMask, 0x8000);
    return scanGraveyard(player, graveyardCardID, graveyardVariant,
                         filterRouteRow15586, &parameter, graveyardMask, 0x8001);
}
}
