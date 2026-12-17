#include "pairs.hpp"

namespace steam_pairs
{
extern "C" int visitGraveyardAndBanishedRow20062(const SelectionRow* row, int player, int) noexcept
{
    const int graveyardCardID = row->cardID;
    const int graveyardVariant = row->variant;
    const unsigned graveyardMask = row->mask;
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  nullptr, nullptr, graveyardMask, 0x8004);
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  nullptr, nullptr, graveyardMask, 0x8005);

    const int banishedCardID = row->cardID;
    const int banishedVariant = row->variant;
    const unsigned banishedMask = row->mask;
    scanBanished(player, banishedCardID, banishedVariant,
                 nullptr, nullptr, banishedMask, 0x240);
    return scanBanished(player, banishedCardID, banishedVariant,
                        nullptr, nullptr, banishedMask, 0x241);
}
}
