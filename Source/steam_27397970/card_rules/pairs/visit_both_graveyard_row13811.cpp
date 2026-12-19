#include "pairs.hpp"

namespace steam_pairs
{
extern "C" int visitBothGraveyardRow13811(const SelectionRow* row, int player, int) noexcept
{
    const int graveyardVariant = row->variant;
    const int graveyardCardID = row->cardID;
    const unsigned graveyardMask = row->mask;
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  deckPermissionRule, nullptr, graveyardMask, 0);
    return scanGraveyard(player, graveyardCardID, graveyardVariant,
                         deckPermissionRule, nullptr, graveyardMask, 1);
}
}
