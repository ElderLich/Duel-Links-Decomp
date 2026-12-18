#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow8150(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow8150, nullptr, row->mask, 0x4000);
}
}
