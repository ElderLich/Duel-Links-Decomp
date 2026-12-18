#include "filters.hpp"

namespace steam_filters
{
extern "C" int scanGraveyardWithPileRule(const SelectionRow* row, int player) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant, sharedPileCandidate,
                         nullptr, row->mask, 0);
}
}
