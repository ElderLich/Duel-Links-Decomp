#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow5654(const SelectionRow* row, int, int selectedPlayer) noexcept
{
    return scanGraveyard(selectedPlayer, row->cardID, row->variant,
                         nullptr, nullptr, row->mask, 0);
}
}
