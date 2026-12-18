#include "pairs.hpp"

namespace steam_pairs
{
extern "C" int visitBothBanishedRow12074(const SelectionRow* row, int player, int) noexcept
{
    const int banishedCardID = row->cardID;
    const int banishedVariant = row->variant;
    const unsigned banishedMask = row->mask;
    scanBanished(player, banishedCardID, banishedVariant,
                 nullptr, nullptr, banishedMask, 0);
    return scanBanished(player, banishedCardID, banishedVariant,
                        nullptr, nullptr, banishedMask, 1);
}
}
