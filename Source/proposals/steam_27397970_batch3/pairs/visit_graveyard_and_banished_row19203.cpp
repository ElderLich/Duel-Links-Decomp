#include "pairs.hpp"

namespace steam_pairs
{
extern "C" int visitGraveyardAndBanishedRow19203(const SelectionRow* row, int player, int) noexcept
{
    scanGraveyard(player, row->cardID, row->variant,
                  filterVisitRow19203, nullptr, row->mask, 4);
    return scanBanished(player, row->cardID, row->variant,
                        filterVisitRow19203, nullptr, row->mask, 0x40);
}
}
