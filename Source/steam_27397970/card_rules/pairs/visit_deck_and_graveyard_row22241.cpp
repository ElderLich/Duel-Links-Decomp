#include "pairs.hpp"

namespace steam_pairs
{
extern "C" int visitDeckAndGraveyardRow22241(const SelectionRow* row, int player, unsigned short value) noexcept
{
    const int deckMode = static_cast<int>((static_cast<unsigned>(value) << 25));
    scanDeck(player, row->cardID, row->variant,
             nullptr, nullptr, row->mask, deckMode);
    return scanGraveyard(player, row->cardID, row->variant,
                         nullptr, nullptr, row->mask, 4);
}
}
