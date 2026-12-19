#include "pairs.hpp"

namespace steam_pairs
{
extern "C" int visitGraveyardAndBanishedRow19367(const SelectionRow* row, int player, unsigned short value) noexcept
{
    const unsigned flags = ((static_cast<unsigned>(value) + 1u) << 17) | 0x200000u;
    const unsigned graveyardMask = row->mask | flags;
    const int graveyardVariant = row->variant;
    const int graveyardCardID = row->cardID;
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  filterBanishedRow19827, nullptr, graveyardMask, 0);
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  filterBanishedRow19827, nullptr, graveyardMask, 1);

    const unsigned banishedMask = row->mask | flags;
    const int banishedVariant = row->variant;
    const int banishedCardID = row->cardID;
    scanBanished(player, banishedCardID, banishedVariant,
                 filterBanishedRow19827, nullptr, banishedMask, 0x40);
    return scanBanished(player, banishedCardID, banishedVariant,
                        filterBanishedRow19827, nullptr, banishedMask, 0x41);
}
}
