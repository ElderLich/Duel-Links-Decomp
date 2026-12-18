#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow8393(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow8393, nullptr, row->mask, 8);
}
}
