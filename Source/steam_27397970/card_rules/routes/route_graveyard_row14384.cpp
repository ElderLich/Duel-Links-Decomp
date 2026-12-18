#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeGraveyardRow14384(const SelectionRow* row, int player, int value) noexcept
{
    int parameter = value;
    const int graveyardCardID = row->cardID;
    const int graveyardVariant = row->variant;
    const unsigned graveyardMask = row->mask;
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  differentSelectionKey, &parameter, graveyardMask, 8);
    return scanGraveyard(player, graveyardCardID, graveyardVariant,
                         differentSelectionKey, &parameter, graveyardMask, 9);
}
}
