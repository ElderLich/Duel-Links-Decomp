#include "pairs.hpp"

namespace steam_pairs
{
extern "C" int visitBothGraveyardRow14066(const SelectionRow* row, int player, int) noexcept
{
    const int graveyardVariant = row->variant;
    const int graveyardCardID = row->cardID;
    const unsigned graveyardMask = row->mask;
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  filterVisitRow14066, nullptr, graveyardMask, 8);
    return scanGraveyard(player, graveyardCardID, graveyardVariant,
                         filterVisitRow14066, nullptr, graveyardMask, 9);
}
}
