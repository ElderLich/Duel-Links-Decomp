#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow12330(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow12330, nullptr, row->mask, 0x1000);
}
}
