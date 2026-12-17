#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeBanishedRow9498(const SelectionRow* row, int player, int value) noexcept
{
    int parameter = value;
    const int banishedCardID = row->cardID;
    const int banishedVariant = row->variant;
    const unsigned banishedMask = row->mask;
    scanBanished(player, banishedCardID, banishedVariant,
                 filterRouteRow9498, &parameter, banishedMask, 0x44);
    return scanBanished(player, banishedCardID, banishedVariant,
                        filterRouteRow9498, &parameter, banishedMask, 0x45);
}
}
