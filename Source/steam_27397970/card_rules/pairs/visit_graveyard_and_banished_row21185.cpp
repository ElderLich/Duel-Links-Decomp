#include "pairs.hpp"

namespace steam_pairs
{
extern "C" int visitGraveyardAndBanishedRow21185(const SelectionRow* row, int player, int) noexcept
{
    scanGraveyard(player, row->cardID, row->variant,
                  filterVisitRow21185, nullptr, row->mask, 4);
    return scanBanished(player, row->cardID, row->variant,
                        filterVisitRow21185, nullptr, row->mask, 0x40);
}
}
