#include "pairs.hpp"

namespace steam_pairs
{
extern "C" int visitBothGraveyardRow9920(const SelectionRow* row, int player, int) noexcept
{
    const int graveyardCardID = row->cardID;
    const int graveyardVariant = row->variant;
    const unsigned graveyardMask = row->mask;
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  nullptr, nullptr, graveyardMask, 0x8004);
    return scanGraveyard(player, graveyardCardID, graveyardVariant,
                         nullptr, nullptr, graveyardMask, 0x8005);
}
}
