#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeDeckAndExtraDeckRow17171(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = value;
    scanDeck(player, row->cardID, row->variant,
             filterRouteDeckRow17171, &parameter, row->mask, 0);
    return scanExtraDeck(player, row->cardID, row->variant,
                         filterRouteDeckRow17171, &parameter, row->mask, 0);
}
}
