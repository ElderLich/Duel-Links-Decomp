#include "pairs.hpp"

namespace steam_pairs
{
extern "C" int visitBothBanishedRow12263(const SelectionRow* row, int player, int) noexcept
{
    const int banishedVariant = row->variant;
    const int banishedCardID = row->cardID;
    const unsigned banishedMask = row->mask;
    scanBanished(player, banishedCardID, banishedVariant,
                 filterVisitRow12263, nullptr, banishedMask, 0);
    return scanBanished(player, banishedCardID, banishedVariant,
                        filterVisitRow12263, nullptr, banishedMask, 1);
}
}
