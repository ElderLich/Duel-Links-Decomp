#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeDeckAndExtraDeckRow16421(const SelectionRow* row, int player, int value) noexcept
{
    int parameter = value;
    scanDeck(player, row->cardID, row->variant,
             filterRouteRow16421, &parameter, row->mask, 0x80);
    return scanExtraDeck(player, row->cardID, row->variant,
                         filterRouteRow16421, &parameter, row->mask, 0x200);
}
}
