#include "pairs.hpp"

namespace steam_pairs
{
extern "C" int visitDeckAndGraveyardRow23675(const SelectionRow* row, int player, unsigned char value) noexcept
{
    const int deckMode = static_cast<int>((static_cast<unsigned>(value) << 25) | 4u);
    scanDeck(player, row->cardID, row->variant,
             nullptr, nullptr, row->mask, deckMode);
    return scanGraveyard(player, row->cardID, row->variant,
                         nullptr, nullptr, row->mask, 0xc);
}
}
