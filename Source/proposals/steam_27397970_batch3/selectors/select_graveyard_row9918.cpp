#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow9918(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow9918, nullptr, row->mask, 0);
}
}
