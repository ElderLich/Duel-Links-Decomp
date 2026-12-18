#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow6951(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow6951, nullptr, row->mask, 0);
}
}
