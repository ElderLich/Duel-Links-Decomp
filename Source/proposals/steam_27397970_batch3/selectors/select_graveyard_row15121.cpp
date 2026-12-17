#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow15121(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow15121, nullptr, row->mask, 8);
}
}
