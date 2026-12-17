#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeDeckAndGraveyardRow15540(const SelectionRow* row, int player, int) noexcept
{
    int parameters[] = {205, 333, 0};
    scanDeck(player, row->cardID, row->variant,
             filterRouteRow15540, parameters, 2, 2);
    return scanGraveyard(player, row->cardID, 11324,
                         nullptr, nullptr, 14, 4);
}
}
