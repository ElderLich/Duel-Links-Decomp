#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeGraveyardRow4857(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = row->parameter == -1 ? value : row->parameter;
    const int graveyardCardID = row->cardID;
    const int graveyardVariant = row->variant;
    const unsigned graveyardMask = row->mask;
    const auto graveyardPredicate = row->predicate;
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  graveyardPredicate, &parameter, graveyardMask, 0x1001);
    return scanGraveyard(player, graveyardCardID, graveyardVariant,
                         graveyardPredicate, &parameter, graveyardMask, 0x1000);
}
}
