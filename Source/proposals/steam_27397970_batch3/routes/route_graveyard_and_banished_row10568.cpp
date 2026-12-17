#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeGraveyardAndBanishedRow10568(const SelectionRow* row, int player, int) noexcept
{
    int parameter = player;
    const int graveyardCardID = row->cardID;
    const int graveyardVariant = row->variant;
    const unsigned graveyardMask = row->mask;
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  filterRouteRow10568, &parameter, graveyardMask, 0xc);
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  filterRouteRow10568, &parameter, graveyardMask, 0xd);

    const int banishedPlayer = parameter;
    const int banishedCardID = row->cardID;
    const int banishedVariant = row->variant;
    const unsigned banishedMask = row->mask;
    scanBanished(banishedPlayer, banishedCardID, banishedVariant,
                 filterRouteRow10568, &parameter, banishedMask, 0x44);
    return scanBanished(banishedPlayer, banishedCardID, banishedVariant,
                        filterRouteRow10568, &parameter, banishedMask, 0x45);
}
}
