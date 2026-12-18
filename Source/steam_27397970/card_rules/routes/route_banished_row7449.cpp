#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeBanishedRow7449(const SelectionRow* row, int player, unsigned char value) noexcept
{
    const unsigned otherSide = (1u - static_cast<unsigned>(player)) & 0xffu;
    int parameter = static_cast<int>(otherSide | (static_cast<unsigned>(value) << 8));
    const int banishedCardID = row->cardID;
    const int banishedVariant = row->variant;
    const unsigned banishedMask = row->mask;
    scanBanished(player, banishedCardID, banishedVariant,
                 filterRouteRow7449, &parameter, banishedMask, 0);
    return scanBanished(player, banishedCardID, banishedVariant,
                        filterRouteRow7449, &parameter, banishedMask, 1);
}
}
