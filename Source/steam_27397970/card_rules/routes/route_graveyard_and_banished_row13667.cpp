#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeGraveyardAndBanishedRow13667(const SelectionRow* row, int player, unsigned short value) noexcept
{
    const unsigned flags = (static_cast<unsigned>(value) | 16u) << 17;
    int parameter = player;
    const int graveyardCardID = row->cardID;
    const int graveyardVariant = row->variant;
    const unsigned graveyardMask = row->mask | flags;
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  filterRouteRow10568, &parameter, graveyardMask, 0);
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  filterRouteRow10568, &parameter, graveyardMask, 1);

    const int banishedPlayer = parameter;
    const int banishedCardID = row->cardID;
    const int banishedVariant = row->variant;
    const unsigned banishedMask = row->mask | flags;
    scanBanished(banishedPlayer, banishedCardID, banishedVariant,
                 filterRouteRow10568, &parameter, banishedMask, 0x40);
    return scanBanished(banishedPlayer, banishedCardID, banishedVariant,
                        filterRouteRow10568, &parameter, banishedMask, 0x41);
}
}
