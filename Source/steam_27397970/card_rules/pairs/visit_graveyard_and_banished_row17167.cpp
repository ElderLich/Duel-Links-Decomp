#include "pairs.hpp"

namespace steam_pairs
{
extern "C" int visitGraveyardAndBanishedRow17167(const SelectionRow* row, int player, int) noexcept
{
    const int graveyardCardID = row->cardID;
    const int graveyardVariant = row->variant;
    const unsigned graveyardMask = row->mask;
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  filterVisitRow17167, nullptr, graveyardMask, 0);
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  filterVisitRow17167, nullptr, graveyardMask, 1);

    const int banishedCardID = row->cardID;
    const int banishedVariant = row->variant;
    const unsigned banishedMask = row->mask;
    scanBanished(player, banishedCardID, banishedVariant,
                 filterVisitRow17167, nullptr, banishedMask, 0x40);
    return scanBanished(player, banishedCardID, banishedVariant,
                        filterVisitRow17167, nullptr, banishedMask, 0x41);
}
}
