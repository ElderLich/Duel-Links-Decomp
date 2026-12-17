#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeBanishedRow24434(const SelectionRow* row, int player, unsigned short value) noexcept
{
    const unsigned side = static_cast<unsigned short>(player);
    int parameter = static_cast<int>(side | (static_cast<unsigned>(value) << 16));
    const int banishedCardID = row->cardID;
    const int banishedVariant = row->variant;
    const unsigned banishedMask = row->mask;
    scanBanished(player, banishedCardID, banishedVariant,
                 filterRouteRow24434, &parameter, banishedMask, 0x44);
    return scanBanished(player, banishedCardID, banishedVariant,
                        filterRouteRow24434, &parameter, banishedMask, 0x45);
}
}
