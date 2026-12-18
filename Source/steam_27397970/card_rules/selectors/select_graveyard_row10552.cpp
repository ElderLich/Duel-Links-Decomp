#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow10552(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow10552, nullptr, row->mask, 8);
}
}
