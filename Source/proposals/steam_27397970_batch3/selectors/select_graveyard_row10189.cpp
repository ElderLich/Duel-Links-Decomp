#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow10189(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow10189, nullptr, row->mask, 0x1000);
}
}
