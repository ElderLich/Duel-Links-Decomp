#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow17659(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterDeckRow12786, nullptr, row->mask, 0);
}
}
