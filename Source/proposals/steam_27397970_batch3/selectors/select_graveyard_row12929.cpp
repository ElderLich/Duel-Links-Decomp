#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow12929(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow12929, nullptr, row->mask, 0);
}
}
