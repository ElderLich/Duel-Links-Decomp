#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow14268(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterDeckRow14269, nullptr, row->mask, 0);
}
}
