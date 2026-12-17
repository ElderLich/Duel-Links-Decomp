#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow8472(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterExtraDeckRow12174, nullptr, row->mask, 0x1000);
}
}
