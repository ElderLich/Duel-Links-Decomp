#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeGraveyardAndBanishedRow15549(const SelectionRow* row, int player, int value) noexcept
{
    int parameter = value;
    scanGraveyard(player, row->cardID, row->variant,
                  filterRouteRow15549, &parameter, row->mask, 0xc);
    return scanBanished(player, row->cardID, row->variant,
                        filterRouteRow15549, &parameter, row->mask, 0x44);
}
}
