#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeGraveyardAndBanishedRow9606(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = row->parameter == -1 ? value : row->parameter;
    const int graveyardCardID = row->cardID;
    const int graveyardVariant = row->variant;
    const unsigned graveyardMask = row->mask;
    const auto graveyardPredicate = row->predicate;
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  graveyardPredicate, &parameter, graveyardMask, 0);
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  graveyardPredicate, &parameter, graveyardMask, 1);

    const int banishedCardID = row->cardID;
    const int banishedVariant = row->variant;
    const unsigned banishedMask = row->mask;
    const auto banishedPredicate = row->predicate;
    scanBanished(player, banishedCardID, banishedVariant,
                 banishedPredicate, &parameter, banishedMask, 0x40);
    return scanBanished(player, banishedCardID, banishedVariant,
                        banishedPredicate, &parameter, banishedMask, 0x41);
}
}
