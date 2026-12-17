#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectBanishedRow11498(const SelectionRow* row, int player, int) noexcept
{
    return scanBanished(player, row->cardID, row->variant,
                        filterBanishedRow11498, nullptr, row->mask, 0x44);
}
}
