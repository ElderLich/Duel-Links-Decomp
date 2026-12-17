#include "pairs.hpp"

namespace steam_pairs
{
extern "C" int visitDeckAndGraveyardRow23149(const SelectionRow* row, int player, int) noexcept
{
    scanDeck(player, row->cardID, row->variant,
             filterVisitRow23149, nullptr, row->mask, 2);
    return scanGraveyard(player, row->cardID, row->variant,
                         filterVisitRow23149, nullptr, row->mask, 4);
}
}
