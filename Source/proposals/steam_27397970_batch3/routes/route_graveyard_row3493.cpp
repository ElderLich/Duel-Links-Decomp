#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeGraveyardRow3493(const SelectionRow* row, int player, int) noexcept
{
    int parameter = player;
    const int graveyardCardID = row->cardID;
    const int graveyardVariant = row->variant;
    const unsigned graveyardMask = row->mask;
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  filterVisitRow20537, &parameter, graveyardMask, 8);
    return scanGraveyard(player, graveyardCardID, graveyardVariant,
                         filterVisitRow20537, &parameter, graveyardMask, 9);
}
}
