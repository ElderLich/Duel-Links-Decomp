#include "pairs.hpp"

namespace steam_pairs
{
extern "C" int visitGraveyardAndBanishedRow21346(const SelectionRow* row, int player, int) noexcept
{
    scanGraveyard(player, row->cardID, row->variant,
                  filterVisitRow21346, nullptr, row->mask, 4);
    return scanBanished(player, row->cardID, row->variant,
                        filterVisitRow21346, nullptr, row->mask, 0x40);
}
}
