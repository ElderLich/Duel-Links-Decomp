#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeGraveyardAndBanishedRow15032(const SelectionRow* row, int player, int value) noexcept
{
    int parameter = value;
    const int graveyardCardID = row->cardID;
    const int graveyardVariant = row->variant;
    const unsigned graveyardMask = row->mask;
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  filterRouteRow15032, &parameter, graveyardMask, 0);
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  filterRouteRow15032, &parameter, graveyardMask, 1);

    const int banishedCardID = row->cardID;
    const int banishedVariant = row->variant;
    const unsigned banishedMask = row->mask;
    scanBanished(player, banishedCardID, banishedVariant,
                 filterRouteRow15032, &parameter, banishedMask, 0x40);
    return scanBanished(player, banishedCardID, banishedVariant,
                        filterRouteRow15032, &parameter, banishedMask, 0x41);
}
}
