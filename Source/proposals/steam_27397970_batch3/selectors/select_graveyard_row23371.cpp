#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow23371(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow23371, nullptr, row->mask, 0);
}
}
