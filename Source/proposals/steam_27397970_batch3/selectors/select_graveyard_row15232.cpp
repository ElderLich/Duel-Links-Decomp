#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow15232(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow15232, nullptr, row->mask, 0);
}
}
