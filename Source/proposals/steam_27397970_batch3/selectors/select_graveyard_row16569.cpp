#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow16569(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow16569, nullptr, row->mask, 0x2000);
}
}
