#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectBanishedRow19827(const SelectionRow* row, int player, int) noexcept
{
    return scanBanished(player, row->cardID, row->variant,
                        filterBanishedRow19827, nullptr, row->mask, 0x40);
}
}
