#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow19749(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow19749, nullptr, row->mask, 0);
}
}
