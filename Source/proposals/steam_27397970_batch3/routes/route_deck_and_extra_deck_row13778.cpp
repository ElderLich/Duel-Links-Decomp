#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeDeckAndExtraDeckRow13778(const SelectionRow* row, int player, int value) noexcept
{
    int parameter = value;
    scanDeck(player, row->cardID, row->variant,
             filterRouteRow13778, &parameter, row->mask, 2);
    return scanExtraDeck(player, row->cardID, row->variant,
                         filterRouteRow13778, &parameter, row->mask | 0x1000u, 0x80);
}
}
