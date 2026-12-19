#include "pairs.hpp"

namespace steam_pairs
{
extern "C" int visitBothGraveyardRow18006(const SelectionRow* row, int player, int) noexcept
{
    const int graveyardVariant = row->variant;
    const int graveyardCardID = row->cardID;
    const unsigned graveyardMask = row->mask;
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  filterBanishedRow10602, nullptr, graveyardMask, 4);
    return scanGraveyard(player, graveyardCardID, graveyardVariant,
                         filterBanishedRow10602, nullptr, graveyardMask, 5);
}
}
