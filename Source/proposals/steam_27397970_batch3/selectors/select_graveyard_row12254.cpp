#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow12254(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow12254, nullptr, row->mask, 0x1000);
}
}
