#include "pairs.hpp"

namespace steam_pairs
{
extern "C" int visitDeckAndGraveyardRow7621(const SelectionRow* row, int player, int variant) noexcept
{
    scanDeck(player, row->cardID, variant,
             nullptr, nullptr, row->mask, 2);
    return scanGraveyard(player, row->cardID, variant,
                         nullptr, nullptr, row->mask, 4);
}
}
