#include "pairs.hpp"

namespace steam_pairs
{
extern "C" int visitGraveyardAndBanishedRow18842(const SelectionRow* row, int player, int) noexcept
{
    const int graveyardCardID = row->cardID;
    const int graveyardVariant = row->variant;
    const unsigned graveyardMask = row->mask;
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  filterBanishedRow19827, nullptr, graveyardMask, 4);
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  filterBanishedRow19827, nullptr, graveyardMask, 5);

    const int banishedCardID = row->cardID;
    const int banishedVariant = row->variant;
    const unsigned banishedMask = row->mask;
    scanBanished(player, banishedCardID, banishedVariant,
                 filterBanishedRow19827, nullptr, banishedMask, 0x40);
    return scanBanished(player, banishedCardID, banishedVariant,
                        filterBanishedRow19827, nullptr, banishedMask, 0x41);
}
}
