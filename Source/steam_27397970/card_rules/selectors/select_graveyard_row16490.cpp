#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow16490(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterHandRow16489, nullptr, row->mask, 0x1000);
}
}
