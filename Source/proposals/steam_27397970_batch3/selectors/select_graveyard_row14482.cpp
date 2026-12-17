#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow14482(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterDeckRow11554, nullptr, row->mask, 8);
}
}
