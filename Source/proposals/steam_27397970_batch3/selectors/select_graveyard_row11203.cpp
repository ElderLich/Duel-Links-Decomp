#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow11203(const SelectionRow* row, int player, int variant) noexcept
{
    return scanGraveyard(player, row->cardID, variant,
                         filterGraveyardRow11203, nullptr, row->mask, 0x1000);
}
}
