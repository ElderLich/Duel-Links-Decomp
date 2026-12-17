#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow16406(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow16406, nullptr, row->mask, 0x1000);
}
}
