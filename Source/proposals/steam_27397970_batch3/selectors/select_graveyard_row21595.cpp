#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow21595(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow21595, nullptr, row->mask, 8);
}
}
