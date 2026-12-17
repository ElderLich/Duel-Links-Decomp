#include "pairs.hpp"

namespace steam_pairs
{
extern "C" int visitBothGraveyardRow20423(const SelectionRow* row, int player, int) noexcept
{
    const int graveyardCardID = row->cardID;
    const int graveyardVariant = row->variant;
    const unsigned graveyardMask = row->mask;
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  filterBanishedRow19827, nullptr, graveyardMask, 0x8000);
    return scanGraveyard(player, graveyardCardID, graveyardVariant,
                         filterBanishedRow19827, nullptr, graveyardMask, 0x8001);
}
}
