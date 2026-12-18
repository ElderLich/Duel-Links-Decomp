#include "pairs.hpp"

namespace steam_pairs
{
extern "C" int visitGraveyardAndBanishedRow11594(const SelectionRow* row, int player, int) noexcept
{
    scanGraveyard(player, row->cardID, row->variant,
                  filterBanishedRow11498, nullptr, row->mask, 0xc);
    return scanBanished(player, row->cardID, row->variant,
                        filterBanishedRow11498, nullptr, row->mask, 0x44);
}
}
