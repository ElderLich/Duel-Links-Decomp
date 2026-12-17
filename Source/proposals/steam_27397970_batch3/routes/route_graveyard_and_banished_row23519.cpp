#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeGraveyardAndBanishedRow23519(const SelectionRow* row, int player, int) noexcept
{
    int parameter = player;
    const int graveyardCardID = row->cardID;
    const int graveyardVariant = row->variant;
    const unsigned graveyardMask = row->mask;
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  filterRouteRow23519, &parameter, graveyardMask, 0x8004);
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  filterRouteRow23519, &parameter, graveyardMask, 0x8005);

    const int banishedPlayer = parameter;
    const int banishedCardID = row->cardID;
    const int banishedVariant = row->variant;
    const unsigned banishedMask = row->mask;
    scanBanished(banishedPlayer, banishedCardID, banishedVariant,
                 filterRouteRow23519, &parameter, banishedMask, 0x240);
    return scanBanished(banishedPlayer, banishedCardID, banishedVariant,
                        filterRouteRow23519, &parameter, banishedMask, 0x241);
}
}
