#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeBanishedRow18158(const SelectionRow* row, int player, int) noexcept
{
    int parameter = 6;
    const int banishedCardID = row->cardID;
    const int banishedVariant = row->variant;
    const unsigned banishedMask = row->mask;
    scanBanished(player, banishedCardID, banishedVariant,
                 filterRouteRow14872, &parameter, banishedMask, 0x44);
    return scanBanished(player, banishedCardID, banishedVariant,
                        filterRouteRow14872, &parameter, banishedMask, 0x45);
}
}
