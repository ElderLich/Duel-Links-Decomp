#include "pairs.hpp"

namespace steam_pairs
{
extern "C" int visitGraveyardAndBanishedRow21437(const SelectionRow* row, int player, int) noexcept
{
    scanGraveyard(player, row->cardID, row->variant,
                  nullptr, nullptr, row->mask, 0);
    return scanBanished(player, row->cardID, row->variant,
                        nullptr, nullptr, row->mask, 0x40);
}
}
