#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeDeckAndGraveyardRow15539(const SelectionRow* row, int player, unsigned value) noexcept
{
    const unsigned mask = row->mask | ((value & 0xffff0000u) << 1);
    int parameter = static_cast<unsigned short>(value);
    scanDeck(player, row->cardID, row->variant,
             filterRouteRow13478, &parameter, mask, 4);
    return scanGraveyard(player, row->cardID, row->variant,
                         filterRouteRow13478, &parameter, mask, 0xc);
}
}
