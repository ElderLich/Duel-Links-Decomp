#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeGraveyardAndBanishedRow16019(const SelectionRow* row, int player, int value) noexcept
{
    int parameter = value;
    scanGraveyard(player, row->cardID, row->variant,
                  filterRouteRow16019, &parameter, row->mask, 4);
    return scanBanished(player, row->cardID, row->variant,
                        filterRouteRow16019, &parameter, row->mask, 0x40);
}
}
