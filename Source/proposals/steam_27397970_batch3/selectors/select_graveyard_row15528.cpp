#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow15528(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow15528, nullptr, row->mask, 0x1000);
}
}
