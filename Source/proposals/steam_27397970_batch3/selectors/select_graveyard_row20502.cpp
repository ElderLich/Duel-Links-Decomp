#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow20502(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterBanishedRow19827, nullptr, row->mask, 0x10);
}
}
