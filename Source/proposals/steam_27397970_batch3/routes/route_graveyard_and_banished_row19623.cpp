#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeGraveyardAndBanishedRow19623(const SelectionRow* row, int player, int value) noexcept
{
    int parameter = ~value & 0xfe;
    scanGraveyard(player, row->cardID, row->variant,
                  filterRouteRow14872, &parameter, row->mask, 4);
    return scanBanished(player, row->cardID, row->variant,
                        filterRouteRow14872, &parameter, row->mask, 0x40);
}
}
