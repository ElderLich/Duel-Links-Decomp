#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow16548(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow16548, nullptr, row->mask, 0);
}
}
