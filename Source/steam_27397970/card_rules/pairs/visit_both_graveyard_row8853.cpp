#include "pairs.hpp"

namespace steam_pairs
{
extern "C" int visitBothGraveyardRow8853(const SelectionRow* row, int player, unsigned value) noexcept
{
    const int graveyardVariant = row->variant;
    const int graveyardCardID = row->cardID;
    const unsigned graveyardMask = row->mask | (value << 23);
    scanGraveyard(player, graveyardCardID, graveyardVariant,
                  nullptr, nullptr, graveyardMask, 0x1001);
    return scanGraveyard(player, graveyardCardID, graveyardVariant,
                         nullptr, nullptr, graveyardMask, 0x1000);
}
}
