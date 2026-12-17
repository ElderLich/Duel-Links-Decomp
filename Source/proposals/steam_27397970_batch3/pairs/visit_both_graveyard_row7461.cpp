#include "pairs.hpp"

namespace steam_pairs
{
extern "C" int visitBothGraveyardRow7461(const SelectionRow* row, int player, int) noexcept
{
    const int graveyardCardID = row->cardID;
    const int graveyardVariant = row->variant;
    const unsigned graveyardMask = row->mask;
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  filterVisitRow7461, nullptr, graveyardMask, 8);
    return scanGraveyard(player, graveyardCardID, graveyardVariant,
                         filterVisitRow7461, nullptr, graveyardMask, 9);
}
}
