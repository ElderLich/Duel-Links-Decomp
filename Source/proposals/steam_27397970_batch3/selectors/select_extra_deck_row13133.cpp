#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectExtraDeckRow13133(const SelectionRow* row, int player, int) noexcept
{
    return scanExtraDeck(player, row->cardID, row->variant,
                         filterBanishedRow10602, nullptr, row->mask, 0x40);
}
}
