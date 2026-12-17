#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectBanishedRow9527(const SelectionRow* row, int player, int) noexcept
{
    return scanBanished(player, row->cardID, row->variant,
                        filterBanishedRow9527, nullptr, row->mask, 0x40);
}
}
