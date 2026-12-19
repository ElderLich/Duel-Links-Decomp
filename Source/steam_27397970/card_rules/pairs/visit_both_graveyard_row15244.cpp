#include "pairs.hpp"

namespace steam_pairs
{
extern "C" int visitBothGraveyardRow15244(const SelectionRow* row, int player, int) noexcept
{
    const int graveyardVariant = row->variant;
    const int graveyardCardID = row->cardID;
    const unsigned graveyardMask = row->mask;
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  filterGraveyardRow15243, nullptr, graveyardMask, 0x1001);
    return scanGraveyard(player, graveyardCardID, graveyardVariant,
                         filterGraveyardRow15243, nullptr, graveyardMask, 0x1000);
}
}
