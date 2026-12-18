#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow16038(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow16038, nullptr, row->mask, 0x1000);
}
}
