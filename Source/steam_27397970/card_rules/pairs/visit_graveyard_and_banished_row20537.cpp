#include "pairs.hpp"

namespace steam_pairs
{
extern "C" int visitGraveyardAndBanishedRow20537(const SelectionRow* row, int player, int) noexcept
{
    const int graveyardVariant = row->variant;
    const int graveyardCardID = row->cardID;
    const unsigned graveyardMask = row->mask;
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  filterVisitRow20537, nullptr, graveyardMask, 0xc);
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  filterVisitRow20537, nullptr, graveyardMask, 0xd);

    const int banishedVariant = row->variant;
    const int banishedCardID = row->cardID;
    const unsigned banishedMask = row->mask;
    scanBanished(player, banishedCardID, banishedVariant,
                 filterVisitRow20537, nullptr, banishedMask, 0x44);
    return scanBanished(player, banishedCardID, banishedVariant,
                        filterVisitRow20537, nullptr, banishedMask, 0x45);
}
}
