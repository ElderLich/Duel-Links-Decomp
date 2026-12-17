#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeExtraDeckAndGraveyardRow14566(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = value;
    scanExtraDeck(player, row->cardID, row->variant,
                  filterRouteRow14566, &parameter, row->mask, 0);
    return scanGraveyard(player, row->cardID, row->variant,
                         filterRouteRow14566, &parameter, row->mask, 4);
}
}
