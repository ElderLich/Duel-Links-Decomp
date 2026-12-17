#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow13003(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow13003, nullptr, row->mask, 0x1000);
}
}
