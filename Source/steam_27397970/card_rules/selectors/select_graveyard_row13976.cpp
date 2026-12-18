#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow13976(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow13976, nullptr, row->mask, 0x1000);
}
}
