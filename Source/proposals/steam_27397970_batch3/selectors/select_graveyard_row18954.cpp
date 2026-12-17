#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow18954(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow18954, nullptr, row->mask, 0);
}
}
