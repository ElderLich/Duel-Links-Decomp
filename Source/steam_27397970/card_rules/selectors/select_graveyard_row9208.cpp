#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow9208(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow9208, nullptr, row->mask, 1);
}
}
