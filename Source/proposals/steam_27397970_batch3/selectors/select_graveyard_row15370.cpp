#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow15370(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow15370, nullptr, row->mask, 0x1000);
}
}
