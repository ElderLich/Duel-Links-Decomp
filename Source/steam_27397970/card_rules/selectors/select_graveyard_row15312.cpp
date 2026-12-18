#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow15312(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow15312, nullptr, row->mask, 0x1000);
}
}
