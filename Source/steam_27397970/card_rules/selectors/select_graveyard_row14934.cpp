#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow14934(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow14934, nullptr, row->mask, 0);
}
}
