#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeGraveyardAndBanishedRow16039(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = value;
    scanGraveyard(player, row->cardID, row->variant,
                  differentSelectionKey, &parameter, row->mask, 4);
    return scanBanished(player, row->cardID, row->variant,
                        differentSelectionKey, &parameter, row->mask, 0x40);
}
}
