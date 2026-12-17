#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow16899(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow16899, nullptr, row->mask, 8);
}
}
