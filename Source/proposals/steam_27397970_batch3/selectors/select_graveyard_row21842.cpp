#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow21842(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow21842, nullptr, row->mask, 0);
}
}
