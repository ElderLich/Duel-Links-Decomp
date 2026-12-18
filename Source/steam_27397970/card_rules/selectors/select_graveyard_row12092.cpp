#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow12092(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterDeckRow11759, nullptr, row->mask, 8);
}
}
