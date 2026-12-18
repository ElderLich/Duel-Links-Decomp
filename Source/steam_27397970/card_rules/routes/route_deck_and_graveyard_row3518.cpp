#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeDeckAndGraveyardRow3518(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = row->parameter == -1 ? value : row->parameter;
    scanDeck(player, row->cardID, row->variant,
             row->predicate, &parameter, row->mask, 4);
    return scanGraveyard(player, row->cardID, row->variant,
                         row->predicate, &parameter, row->mask, 0xc);
}
}
