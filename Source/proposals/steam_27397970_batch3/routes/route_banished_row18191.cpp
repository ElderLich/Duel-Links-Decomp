#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeBanishedRow18191(const SelectionRow* row, int player, int) noexcept
{
    int parameter = player;
    const int banishedCardID = row->cardID;
    const int banishedVariant = row->variant;
    const unsigned banishedMask = row->mask;
    scanBanished(player, banishedCardID, banishedVariant,
                 filterRouteRow18191, &parameter, banishedMask, 0);
    return scanBanished(player, banishedCardID, banishedVariant,
                        filterRouteRow18191, &parameter, banishedMask, 1);
}
}
