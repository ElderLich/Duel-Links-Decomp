#include "pairs.hpp"

namespace steam_pairs
{
extern "C" int visitBothGraveyardRow7642(const SelectionRow* row, int player, int) noexcept
{
    const int graveyardCardID = row->cardID;
    const int graveyardVariant = row->variant;
    const unsigned graveyardMask = row->mask;
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  filterVisitRow7642, nullptr, graveyardMask, 0x1001);
    return scanGraveyard(player, graveyardCardID, graveyardVariant,
                         filterVisitRow7642, nullptr, graveyardMask, 0x1000);
}
}
