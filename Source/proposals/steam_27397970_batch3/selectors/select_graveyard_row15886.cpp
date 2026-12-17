#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow15886(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow15886, nullptr, row->mask, 8);
}
}
