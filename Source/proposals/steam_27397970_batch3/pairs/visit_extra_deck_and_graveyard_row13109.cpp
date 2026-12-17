#include "pairs.hpp"

namespace steam_pairs
{
extern "C" int visitExtraDeckAndGraveyardRow13109(const SelectionRow* row, int player, int) noexcept
{
    scanExtraDeck(player, row->cardID, row->variant,
                  filterBanishedRow10602, nullptr, row->mask | 0x1000u, 0x40);
    return scanGraveyard(player, row->cardID, row->variant,
                         filterBanishedRow10602, nullptr, row->mask, 4);
}
}
