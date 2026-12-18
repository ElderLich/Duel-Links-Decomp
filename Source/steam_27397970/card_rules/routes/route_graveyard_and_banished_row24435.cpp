#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeGraveyardAndBanishedRow24435(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = value;
    scanGraveyard(player, row->cardID, row->variant,
                  filterRouteRow24435, &parameter, row->mask, 4);
    return scanBanished(player, row->cardID, row->variant,
                        filterRouteRow24435, &parameter, row->mask, 0x40);
}
}
