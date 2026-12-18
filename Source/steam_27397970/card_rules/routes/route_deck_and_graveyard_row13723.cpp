#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeDeckAndGraveyardRow13723(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = value;
    scanDeck(player, row->cardID, row->variant,
             nullptr, nullptr, row->mask, 2);
    return scanGraveyard(player, row->cardID, row->variant,
                         differentSelectionKey, &parameter, row->mask, 4);
}
}
