#include "pairs.hpp"

namespace steam_pairs
{
extern "C" int visitBothBanishedRow19178(const SelectionRow* row, int player, int) noexcept
{
    const int banishedCardID = row->cardID;
    const int banishedVariant = row->variant;
    const unsigned banishedMask = row->mask;
    scanBanished(player, banishedCardID, banishedVariant,
                 filterBanishedRow19827, nullptr, banishedMask, 0x840);
    return scanBanished(player, banishedCardID, banishedVariant,
                        filterBanishedRow19827, nullptr, banishedMask, 0x841);
}
}
