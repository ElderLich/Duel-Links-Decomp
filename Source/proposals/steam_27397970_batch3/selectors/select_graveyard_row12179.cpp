#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow12179(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow12179, nullptr, row->mask, 8);
}
}
