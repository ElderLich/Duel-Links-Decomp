#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow11841(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow11841, nullptr, row->mask, 8);
}
}
