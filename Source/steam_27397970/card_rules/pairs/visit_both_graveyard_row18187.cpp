#include "pairs.hpp"

namespace steam_pairs
{
extern "C" int visitBothGraveyardRow18187(const SelectionRow* row, int player, int) noexcept
{
    const int graveyardVariant = row->variant;
    const int graveyardCardID = row->cardID;
    const unsigned graveyardMask = row->mask;
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  filterVisitRow17167, nullptr, graveyardMask, 4);
    return scanGraveyard(player, graveyardCardID, graveyardVariant,
                         filterVisitRow17167, nullptr, graveyardMask, 5);
}
}
