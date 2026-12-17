#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeGraveyardAndBanishedRow17807(const SelectionRow* row, int player, int value) noexcept
{
    int parameter = value;
    scanGraveyard(player, row->cardID, row->variant,
                  filterRouteRow17807, &parameter, row->mask, 0xc);
    return scanBanished(player, row->cardID, row->variant,
                        filterRouteRow17807, &parameter, row->mask, 0x44);
}
}
